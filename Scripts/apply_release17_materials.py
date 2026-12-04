"""Update the gallery painting and the soil-clue materials in place for release 1.7."""
from pathlib import Path
import json
import unreal

library = unreal.MaterialEditingLibrary
paths = [
    "/Game/MouseMuseum/M_MouseKiss",
    "/Game/CollectionPrototype/Materials/M_CollectionStainOverlay",
    "/Game/CollectionPrototype/Materials/M_CollectionStainedEarth",
    "/Game/Campaign/Materials/M_CampaignStainedEarth",
]
painting_code = """
float2 size=float2(126,168), center=float2(.6374,.5656);
float2 local=(UV-center)*size;
float radius=length(local);
float breath=1.11+.11*sin(Time*2.4);
float influence=1-smoothstep(2.9*breath,6.2,radius);
float2 motif=local/lerp(1,breath,influence);
float r=length(motif), angle=atan2(motif.y,motif.x);
float inside=1-smoothstep(2.35,2.9,r);
float twist=inside*(Time*.38+.20*sin(Time*1.2-r*1.7));
float wave=1+.055*inside*sin(angle*3-r*2+Time*1.5);
float2 flowing=float2(cos(angle+twist),sin(angle+twist))*r*wave;
float2 sampleUV=center+lerp(motif,flowing,inside)/size;
float ring=1-smoothstep(.12,.4,abs(radius-2.9*breath));
return float3(sampleUV,ring*Highlight*2);
"""
for path in paths:
    material = unreal.load_asset(path)
    custom, = [n for n in library.get_material_expressions(material) if isinstance(n,unreal.MaterialExpressionCustom)]
    code = custom.get_editor_property("code")
    if path == paths[0]:
        library.delete_all_material_expressions(material)
        def node(cls, **properties):
            result = library.create_material_expression(material, cls)
            for key, value in properties.items():
                result.set_editor_property(key, value)
            return result

        def connect(source, destination, pin, output=""):
            assert library.connect_material_expressions(source, output, destination, pin), pin

        custom = node(unreal.MaterialExpressionCustom, code=painting_code,
                      output_type=unreal.CustomMaterialOutputType.CMOT_FLOAT3)
        bindings = {"UV": node(unreal.MaterialExpressionTextureCoordinate),
                    "Time": node(unreal.MaterialExpressionTime),
                    "Highlight": node(unreal.MaterialExpressionScalarParameter,
                                      parameter_name="Highlight", default_value=0.0)}
        pins = []
        for name in bindings:
            pin = unreal.CustomInput()
            pin.set_editor_property("input_name", name)
            pins.append(pin)
        custom.set_editor_property("inputs", pins)
        for name, source in bindings.items():
            connect(source, custom, name)

        coords = node(unreal.MaterialExpressionComponentMask, r=True, g=True, b=False, a=False)
        outline = node(unreal.MaterialExpressionComponentMask, r=False, g=False, b=True, a=False)
        connect(custom, coords, "")
        connect(custom, outline, "")
        texture = unreal.load_asset("/Game/MouseMuseum/T_MouseKiss")
        assert texture
        sample = node(unreal.MaterialExpressionTextureSample, texture=texture)
        connect(coords, sample, "UVs")
        paint = node(unreal.MaterialExpressionMultiply, const_b=.82)
        connect(sample, paint, "A", "RGB")
        combined = node(unreal.MaterialExpressionAdd)
        connect(paint, combined, "A")
        connect(outline, combined, "B")
        assert library.connect_material_property(combined, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    elif "ClueVisibility" not in code:
        if path == paths[1]:
            assert ",alpha)" in code, code
            code=code.replace(",alpha)",",alpha*ClueVisibility)")
        else:
            assert "*corridor" in code, code
            code=code.replace("*corridor","*corridor*ClueVisibility")
        inputs = list(custom.get_editor_property("inputs"))
        pin = unreal.CustomInput()
        pin.set_editor_property("input_name","ClueVisibility")
        custom.set_editor_property("inputs",inputs+[pin])
        node=library.create_material_expression(material,unreal.MaterialExpressionScalarParameter)
        node.set_editor_property("parameter_name","ClueVisibility")
        node.set_editor_property("default_value",1.)
        assert library.connect_material_expressions(node,"",custom,"ClueVisibility")
        custom.set_editor_property("code",code)
    library.recompile_material(material)
    assert unreal.EditorAssetLibrary.save_loaded_asset(material,False),path
    if path!=paths[0]:
        assert "ClueVisibility" in [str(n) for n in library.get_scalar_parameter_names(material)],path
report=Path(unreal.Paths.project_saved_dir())/"Validation/Release17/materials.json"
report.parent.mkdir(parents=True,exist_ok=True)
report.write_text(json.dumps(paths,indent=2))
