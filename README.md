# WOoOW (挖哦)

![A pickaxe lies across a game developer’s desk, with the title WOoOW on a sheet of paper.](Docs/ReadmeImages/cover.png)

The Game Jam theme is *emergence*. You stare at a blank page. No ideas. Pick up a pickaxe and see what turns up.

WOoOW is a first-person 3D digging and exploration game for treasure hunters, players who like stories hidden in their surroundings, and game developers who know the feeling of waiting for inspiration. Follow flecks of crystal through the rock. Each swing cuts away the earth until you can reach the ore underneath. Gather enough ore to upgrade your pickaxe and dig deeper. Sometimes you uncover a strange collectible. Sometimes you break through a wall and find yourself under a giant’s table, with your pickaxe still in hand. We wanted searching for an idea to feel like that moment of discovery.

## Play the game

| Edition | Platform | How to play |
| --- | --- | --- |
| **Free Steam demo · recommended** | Windows 64-bit | Choose **Download Demo** on the [WOoOW Steam store page](https://store.steampowered.com/app/5506030/WOoOW/) and launch it from your Steam library to play with Steam achievements. |
| **Standalone download · Demo 1.6.4** | Windows 64-bit | [Download the Windows demo ZIP (1.18 GB)](https://media.githubusercontent.com/media/sd5913/BrainMining/main/WOoOW-Demo-1.6.4-Windows.zip). Extract the entire archive, then double-click `Start Game.cmd`. You can also launch `Windows/WOoOW.exe` directly. Keep the extracted folders together. |
| **TapTap mobile edition** | Android | Open [WOoOW on TapTap](https://www.taptap.cn/app/981986) on an Android phone and follow the installation instructions. The mobile edition uses on-screen touch controls. |

The packaged editions run without the Unreal Editor. Sign in to Steam if you want to earn Steam achievements.

## PC controls

| Input | Action |
| --- | --- |
| W / A / S / D · move the mouse | Move forward, left, back or right. Move the mouse to look around. |
| Left mouse button | Swing the pickaxe to dig through rock and uncover ore or a passage. |
| E | Aim at a nearby item or object and press E to pick it up or interact. |
| Space | Tap to jump. Once you have the jetpack, hold Space to fly upward. |
| Tab | Spend ore to upgrade the pickaxe when you have the materials shown on the HUD. |
| G, then left-click | Once unlocked, press G to equip the bomb and left-click to throw it. Press G again to put it away before throwing. |
| V, then hold the left mouse button | Once unlocked, press V to switch to the drill. Hold the left mouse button to drill and release it to recharge. |

**Your first minute:** Look around the miner’s bedroom for the pickaxe and jetpack. Walk up to each one, aim and press E. Dig open the exit, then use the jetpack to rise through the shaft and reach the first mining area.

## A glimpse underground

| The miner’s bedroom | A fountain of rubber ducks |
| --- | --- |
| ![The pickaxe and jetpack lie on the bedroom floor beside wooden crates.](Docs/ReadmeImages/starting-room.png) | ![Yellow rubber ducks stream from a toilet floating above the clouds.](Docs/ReadmeImages/ducks.png) |

| Gameplay · uncovering copper | Gameplay · meeting the giant |
| --- | --- |
| ![An E prompt appears over a copper deposit exposed by the player’s pickaxe.](output/steam-store-kit-5506030-20261028/07_实机截图/01_mining_gold_2560x1440.png) | ![From beneath a table, the player looks up at a giant in a sunlit room.](output/steam-store-kit-5506030-20261028/07_实机截图/05_giant_room_2560x1440.png) |

## Team

| Member | Contributions |
| --- | --- |
| Ziyi Lin | Managed the project, built the collection system, card-room gameplay and ending, and integrated and optimized the playable journey. |
| Yilang Shen | Built the digging system and the interactions in the computer room and museum. |
| Weiyu Huang | Contributed game programming, music and sound effects, and adapted the game for Android and touch input. |
| Hongfan Chen | Created the game art and developed the visual style of the underground world and its surreal encounters. |

## Project records

| Material | Where to find it |
| --- | --- |
| Team discussions, decisions and next steps | [Discussion records on Feishu](https://ccnpq9hbxmkm.feishu.cn/wiki/FHx0wPaVmifEWrkAeKOccrf5nKd) · [PDF copy](Discussion%20Records.pdf) |
| Art and programming requirements | [Requirement list on Feishu](https://ccnpq9hbxmkm.feishu.cn/wiki/S0olwMfsOiG6a4kFvcjc5ub6nGh) · [Excel copy](Requirement%20List.xlsx) |
| What players experienced and what changed | [Playtest and Feedback](Playtest-and-Feedback.md) includes in-person observations, player reviews, screenshots and English translations. |
| Gameplay implementation and audio credits | [MainGame guide](Docs/Guides/README_MainGame.md) · [Technical index](Docs/PROJECT_INDEX.md) · [Audio sources and licences](Docs/MainGameAudioResources.md) |

If Feishu asks for a passcode, the PDF and Excel copies open directly from this repository.

## Run from source on Windows

Install **Unreal Engine 5.8.2**, Visual Studio 2022 with **Game development with C++**, the MSVC toolchain, a compatible Windows SDK, Git, and Git LFS. Maps, models and other large assets use LFS. The [Unreal project file](BrainMining.uproject) lists the required plugins. The editor expects the engine’s AllToolsets and ModelContextProtocol plugins. Project-specific plugins are included in the repository.

Clone the project and fetch the assets from PowerShell:

```powershell
git lfs install
git clone https://github.com/sd5913/BrainMining.git
Set-Location BrainMining
git lfs pull
git lfs fsck
```

Close Unreal Editor and set the engine path below to your local installation. Build the editor target, then launch the main game:

```powershell
$env:UE_ENGINE_ROOT = 'C:\UE_5.8'
powershell -NoProfile -ExecutionPolicy Bypass -File .\Scripts\Build_Safe.ps1 -EngineRoot $env:UE_ENGINE_ROOT
if ($LASTEXITCODE -ne 0) { throw 'BrainMiningEditor build failed.' }
.\Scripts\Launchers\Play_MainGame.cmd
```

The course build starts in `/Game/MainGame/Maps/Lvl_MainGame`. To play inside the editor, open `BrainMining.uproject` after compiling, load that map and click **Play**. Allow extra time and disk space on the first launch for shaders and derived data. [Level and prototype guides](Docs/Guides/) · [Startup and memory notes](Docs/StartupMemory.md)
