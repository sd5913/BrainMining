"""Exercise both third-passage sculptures in MainGame PIE with an isolated user directory."""
import json
from pathlib import Path
import time
import traceback

import unreal


editor = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem)
levels = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
output = Path(unreal.Paths.project_dir()).resolve() / 'Saved/Validation/NeuralRocks/runtime.json'
records = []
V = unreal.Vector


def verify():
    while not editor.get_game_world():
        yield
    world = editor.get_game_world()
    actors = lambda cls: unreal.GameplayStatics.get_all_actors_of_class(world, cls)
    while not actors(unreal.MiningExhibitHall) or not actors(unreal.MiningExhibitHall)[0].get_editor_property('bReady'):
        yield
    hall = actors(unreal.MiningExhibitHall)[0]
    for opening in actors(unreal.MiningOpening):
        opening.start_game()
        opening.confirm_new_game(True)
    while any(not o.get_editor_property('bFinished') for o in actors(unreal.MiningOpening)):
        yield
    hall.set_editor_property('linear_campaign', False)
    assert hall.enter_area(4)
    hall.set_editor_property('linear_campaign', True)
    region = next(r for r in actors(unreal.MiningExternalRegion) if r.actor_has_tag('BM_Campaign_MainGame03'))
    pawn = unreal.GameplayStatics.get_player_pawn(world, 0)
    pc = unreal.GameplayStatics.get_player_controller(world, 0)
    instance = unreal.GameplayStatics.get_game_instance(world)
    session = next(s for s in unreal.ObjectIterator(unreal.MiningExperienceSubsystem) if s.get_outer() == instance)
    assert session.toggle_developer_menu()
    for _ in range(4):
        assert session.developer_grant_tool(0)
    session.toggle_developer_menu()
    movement = pawn.get_component_by_class(unreal.MiningCharacterMovementComponent)
    capsule = pawn.get_component_by_class(unreal.CapsuleComponent)
    rocks = sorted((a for a in actors(unreal.GeneratedMiningRock) if a.actor_has_tag('BM_NeuralDetail')),
                   key=lambda a: a.get_actor_label())
    assert len(rocks) == 2
    contacts = []
    for rock in rocks:
        mesh = rock.rock_mesh.get_dynamic_mesh()
        volume = lambda: unreal.GeometryScript_MeshQueries.get_mesh_volume_area(mesh)[1]
        before = volume()
        assert before > 0, ('inverted solid', rock.get_name(), before)
        center, half, _ = unreal.SystemLibrary.get_component_bounds(rock.rock_mesh)
        other = rocks[1-rocks.index(rock)]
        side = 1 if center.y < unreal.SystemLibrary.get_component_bounds(other.rock_mesh)[0].y else -1
        direction = V(0, -side, 0)
        stand = center - direction * 240
        pawn.set_actor_location(stand, False, True)
        movement.stop_movement_immediately()
        movement.set_movement_mode(unreal.MovementMode.MOVE_FLYING)
        for _ in range(12):
            yield

        def ray(start, end):
            hit = unreal.SystemLibrary.line_trace_single(world, start, end, unreal.TraceTypeQuery.ECC_VISIBILITY,
                                                         True, [pawn], unreal.DrawDebugTrace.NONE, True)
            return hit.to_tuple() if hit else None

        contact = None
        for height in (.35, .55, .15, -.1):
            for offset in (0, -.25, .25, -.5, .5):
                aim = center + V(half.x*offset, 0, half.z*height)
                hit = ray(aim-direction*235, aim+direction*145)
                if hit and hit[0] and hit[9] == rock and hit[6].dot(direction) < 0:
                    contact = hit
                    break
            if contact:
                break
        assert contact, ('outside ray must hit the visible sculpture face', rock.get_name(), center, half)
        point = contact[5]
        contacts.append((point, contact[6]))
        start, end = point - direction*110, point + direction*42
        def blocked(a, b):
            hit = unreal.SystemLibrary.capsule_trace_single(world, a, b, capsule.get_scaled_capsule_radius(),
                capsule.get_scaled_capsule_half_height(), unreal.TraceTypeQuery.ECC_VISIBILITY, False,
                [pawn], unreal.DrawDebugTrace.NONE, True)
            return hit.to_tuple()[9] if hit and hit.to_tuple()[0] else None
        assert blocked(start, end), 'An intact sculpture must obstruct the test corridor'
        eye = point - direction*155
        eye_offset = pawn.get_actor_eyes_view_point()[0] - pawn.get_actor_location()
        pawn.set_actor_location(eye-eye_offset, False, True)
        pc.set_control_rotation(unreal.MathLibrary.find_look_at_rotation(eye, point))
        for _ in range(12):
            yield
        unreal.MiningGUIEditorLibrary.send_preview_key(pc, 'LeftMouseButton', True)
        until = time.monotonic()+6
        while rock.successful_cuts == 0 and time.monotonic() < until:
            yield
        unreal.MiningGUIEditorLibrary.send_preview_key(pc, 'LeftMouseButton', False)
        assert rock.successful_cuts, ('pickaxe strike did not commit', rock.last_status)
        partial = volume()
        assert 0 <= partial < before, ('pickaxe must remove solid volume', before, partial)

        # Remove the remaining branches using the same pickaxe cut entry point.
        frame = unreal.Transform(rotation=unreal.MathLibrary.make_rot_from_x(direction))
        for height in (-.60, .40, .85):
            for lateral in (-.55, .45):
                if rock.triangle_count == 0:
                    break
                frame.translation = center + V(half.x*lateral, 0, half.z*height)
                rock.mine_pickaxe(frame, V(190, 175, 175), 23, .2)
                while rock.last_status == 'Hit accepted: finishing terrain cut' or region.generated_rock.get_editor_property('bCutPending'):
                    yield
        assert rock.triangle_count == 0, ('remaining visible geometry', rock.triangle_count)
        for a, b in ((start, end), (end, start)):
            obstacle = blocked(a, b)
            assert obstacle is None, ('Residual collision in the excavated path', obstacle, point.to_tuple())
        pawn.set_actor_location(start, False, True)
        for target in (end, start):
            pawn.set_actor_location(target, True, False)
            assert pawn.get_actor_location().distance(target) < 2, ('player capsule trapped', rock.get_name(), target)
        rock.reset_rock()
        assert abs(volume()-before) < 1 and blocked(start, end), 'reset must restore the original collision'
        records.append(dict(actor=rock.get_name(), volume_before=before, volume_after_first_pickaxe=partial,
                            completely_mined=True, capsule_entered_and_exited=True, reset=True))

    saves = next(s for s in unreal.ObjectIterator(unreal.MiningSaveSubsystem) if s.get_outer() == instance)
    first, second = rocks
    assert first.mine_sphere(contacts[0][0], 65)
    while first.last_status == 'Hit accepted: finishing terrain cut':
        yield
    partial = unreal.GeometryScript_MeshQueries.get_mesh_volume_area(first.rock_mesh.get_dynamic_mesh())[1]
    assert 0 < partial < records[0]['volume_before']
    # A pre-fix player could enter the second sculpture without ever striking it.
    embedded = contacts[1][0] - contacts[1][1]*2
    pawn.set_actor_location(embedded, False, True)
    assert saves.save_progress()
    first.reset_rock()
    assert saves.load_progress()
    assert abs(unreal.GeometryScript_MeshQueries.get_mesh_volume_area(first.rock_mesh.get_dynamic_mesh())[1]-partial) < 1
    assert second.triangle_count > 0
    # Version is a serialized, non-editable int. Downgrade only its tagged value
    # in the dedicated QA slot to exercise the legacy restore and cache paths.
    slot = Path(unreal.Paths.project_saved_dir())/'SaveGames/NeuralRocksQA.sav'
    blob = slot.read_bytes()
    version = bytes.fromhex('08000000') + b'Version\0' + bytes.fromhex('0c000000') + b'IntProperty\0'
    version += bytes.fromhex('00000000 04000000 00')
    old_value = version + (7).to_bytes(4, 'little')
    assert blob.count(old_value) == 1
    slot.write_bytes(blob.replace(old_value, version + (6).to_bytes(4, 'little')))
    assert saves.load_progress()
    assert first.triangle_count == 0 and second.triangle_count > 0
    assert pawn.get_actor_location().distance(embedded) > 100, 'Legacy player recovered into the aisle'
    yield
    yield
    assert saves.save_progress()
    for rock in rocks:
        rock.reset_rock()
    assert saves.load_progress() and first.triangle_count == 0 and second.triangle_count > 0


def tick(_):
    global finished
    if finished:
        if not editor.get_game_world():
            unreal.unregister_slate_post_tick_callback(handle)
            unreal.SystemLibrary.execute_console_command(editor.get_editor_world(), 'QUIT_EDITOR')
        return
    try:
        assert time.monotonic() < deadline, 'PIE check timed out'
        next(checks)
        return
    except StopIteration:
        error = None
    except Exception:
        error = traceback.format_exc()
        unreal.log_error(error)
    finished = True
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(json.dumps(dict(passed=error is None, rocks=records, error=error), indent=2))
    levels.editor_request_end_play()


assert '-userdir=' in unreal.SystemLibrary.get_command_line().lower()
assert '-miningsaveslot=neuralrocksqa' in unreal.SystemLibrary.get_command_line().lower()
assert levels.load_level('/Game/MainGame/Maps/Lvl_MainGame')
checks, finished, deadline = verify(), False, time.monotonic()+180
unreal.EditorPythonScripting.set_keep_python_script_alive(True)
handle = unreal.register_slate_post_tick_callback(tick)
unreal.MiningGUIEditorLibrary.start_floating_preview()
