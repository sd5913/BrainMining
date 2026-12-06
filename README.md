# WOoOW (挖哦)

![A pickaxe lies across a game developer’s desk, with the title WOoOW on a sheet of paper.](Docs/ReadmeImages/cover.png)

A digging and exploration game about “Emergence.” Game Jam’s here, but you’re out of ideas? Dig into your mind! Explore, find treasures, and see what emerges!

## Playing the game is a journey of finding inspiration

You’ve just found out that the Game Jam theme is “Emergence.” Time to get up and dig for some inspiration!

You’re inside your own mind. The things you encounter and collect along the way are your thoughts on what “emergence” means. Keep moving forward and exploring until you finally come up with an idea for this game!

<p>
  <img src="Docs/ReadmeImages/starting-room.png" alt="The pickaxe and jetpack on the bedroom floor beside wooden crates." width="48%">
  <img src="Docs/ReadmeImages/ducks.png" alt="Rubber ducks streaming from a toilet above the clouds." width="48%">
</p>

<p>
  <img src="Docs/ReadmeImages/office.png" alt="Rows of empty desks and glowing monitors under fluorescent lights." width="48%">
  <img src="Docs/ReadmeImages/sunlit-room.jpg" alt="Afternoon light falls across a stack of books under a giant table." width="48%">
</p>

<p>
  <img src="output/steam-store-kit-5506030-20261028/07_实机截图/01_mining_gold_2560x1440.png" alt="An E prompt over a copper deposit freshly exposed by the pickaxe." width="48%">
  <img src="output/steam-store-kit-5506030-20261028/07_实机截图/05_giant_room_2560x1440.png" alt="The player looking up at a giant from beneath a table." width="48%">
</p>

## Play the game

| Edition | Platform | How to play |
| --- | --- | --- |
| **Free Steam demo (recommended)** | Windows 64-bit | Choose **Download Demo** on the [WOoOW Steam store page](https://store.steampowered.com/app/5506030/WOoOW/) and launch it from your Steam library to play with Steam achievements. |
| **Standalone demo 1.7.2** | Windows 64-bit | [Download the Windows demo ZIP (1.18 GB)](https://media.githubusercontent.com/media/sd5913/BrainMining/main/WOoOW-Demo-1.7.2-Windows.zip). Extract the entire archive, then double-click `Start Game.cmd`. You can also launch `Windows/WOoOW.exe` directly. Keep the extracted folders together. |
| **TapTap mobile edition** | Android | Open [WOoOW on TapTap](https://www.taptap.cn/app/981986) on an Android phone and follow the installation instructions. The mobile edition uses on-screen touch controls. |

The packaged editions run without the Unreal Editor. Sign in to Steam if you want to earn Steam achievements.

## PC controls

| Input | Action |
| --- | --- |
| W / A / S / D and mouse movement | Move forward, left, back or right. Move the mouse to look around. |
| Left mouse button | Swing the pickaxe to dig through rock and uncover ore or a passage. |
| E | Aim at a nearby item or object and press E to pick it up or interact. |
| Space | Tap to jump. Once you have the jetpack, hold Space to fly upward. |
| Tab | Spend ore to upgrade the pickaxe when you have the materials shown on the HUD. |
| G, then left-click | Once unlocked, press G to equip the bomb and left-click to throw it. Press G again to put it away before throwing. |
| V, then hold the left mouse button | Once unlocked, press V to switch to the drill. Hold the left mouse button to drill and release it to recharge. |

**Your first minute:** Look around the miner’s bedroom for the pickaxe and jetpack. Walk up to each one, aim and press E. Dig open the exit, then use the jetpack to rise through the shaft and reach the first mining area.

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
| Team discussions, decisions and next steps | [Open discussion records on Feishu](https://ccnpq9hbxmkm.feishu.cn/wiki/FHx0wPaVmifEWrkAeKOccrf5nKd) or [download the PDF](https://github.com/sd5913/BrainMining/raw/refs/heads/main/Discussion%20Records.pdf) |
| Art and programming requirements | [Open the requirement list on Feishu](https://ccnpq9hbxmkm.feishu.cn/wiki/S0olwMfsOiG6a4kFvcjc5ub6nGh) or [download the Excel workbook](https://github.com/sd5913/BrainMining/raw/refs/heads/main/Requirement%20List.xlsx) |
| What players experienced and what changed | [Playtest and Feedback](Playtest-and-Feedback.md) includes in-person observations, player reviews, screenshots and English translations. |
| Team contributions, third-party assets, tools and AI use | [Credits and AI Use](Credits-and-AI.md) |

Both Feishu documents use the same access code: `polyu5913`. If you can’t open a Feishu link, use the download link in the same row to save a local copy.

## Run from source on Windows

Install **Unreal Engine 5.8.2**, Visual Studio 2022 with **Game development with C++**, the MSVC toolchain, and a compatible Windows SDK. The [Unreal project file](BrainMining.uproject) lists the required plugins. The editor expects the engine’s AllToolsets and ModelContextProtocol plugins. Project-specific plugins are included in the repository.

**Full project ZIP:** Open the [Google Drive folder for the UE development project](https://drive.google.com/drive/folders/1dfICybhv4WWDr6my3fX7AKSrOeICd5dQ?usp=drive_link) for `BrainMining-UE5.8.2-Development-Project.zip` (20.79 GB download, 24.25 GB extracted). The archive includes the C++ source, maps, plugins, original art, and full Git LFS assets. After extraction, open PowerShell in the `BrainMining` folder containing `BrainMining.uproject` and skip ahead to the build step below.

**Git clone:** For version history and team development, install Git and Git LFS, then run:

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

The course build starts in `/Game/MainGame/Maps/Lvl_MainGame`. To play inside the editor, open `BrainMining.uproject` after compiling, load that map and click **Play**. Allow extra time and disk space on the first launch for shaders and derived data. [Level and prototype guides](Docs/Guides/) and [startup and memory notes](Docs/StartupMemory.md)
