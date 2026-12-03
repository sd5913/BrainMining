# 挖哦 WOoOW

![《挖哦》封面，一把矿镐落在游戏开发者的书桌上](Docs/ReadmeImages/cover.png)

Game Jam 的题目是「涌现」，可你盯着白纸，连第一个点子也想不出来。那就拿起镐子，往下挖一挖吧！

《挖哦》是一款第一人称 3D 挖掘探索游戏，献给喜欢寻宝、怪诞故事的玩家，也献给每个在 Game Jam 里苦等灵感的开发者。循着岩壁间的碎晶挥镐，泥土会一层层剥落，露出可以拾取的矿石。攒够材料就能升级矿镐，向更深处开路。有时镐下藏着一件古怪的收藏品；有时岩壁豁然开朗，你竟然站在一间家具比自己高出数倍的房间里。我们想把找点子的过程做成这样的地下奇遇，让每一次「再挖一下」都有机会通往一个意料之外的地方。

## 从哪里开始玩

| 版本 | 平台 | 启动方式 |
| --- | --- | --- |
| **Steam 免费试玩版（推荐）** | Windows 64 位 | 在[《挖哦》Steam 商店页](https://store.steampowered.com/app/5506030/WOoOW/)选择下载试玩版，通过 Steam 客户端启动，可体验 Steam 成就。 |
| **独立下载 · Demo 1.6.4** | Windows 64 位 | [下载 Windows Demo 压缩包（约 1.18 GB）](https://media.githubusercontent.com/media/sd5913/BrainMining/main/WOoOW-Demo-1.6.4-Windows.zip)。完整解压后双击最外层的 `Start Game.cmd`，也可以直接运行 `Windows/WOoOW.exe`。 |
| **TapTap 移动版** | Android | 用 Android 手机打开[《挖哦》TapTap 页面](https://www.taptap.cn/app/981986)，按页面提示安装。移动版使用屏幕触控，以下按键适用于 PC。 |

试玩成品无需安装 Unreal Engine。PC 下载包需要保留完整的 `Windows` 文件夹；通过 Steam 体验成就时，请先登录自己的 Steam 账号。

## 游戏操作 · PC 键鼠

| 按键 | 动作 |
| --- | --- |
| W / A / S / D、移动鼠标 | 前后左右移动、环顾四周。 |
| 鼠标左键 | 挥镐挖掘，挖开岩土，露出矿石和通路。 |
| E | 靠近并瞄准目标，按提示拾取或互动。 |
| 空格 | 轻按跳跃；取得喷气背包后，按住空格喷气上升。 |
| Tab | 材料足够时，消耗矿石升级矿镐。 |
| G，然后点击鼠标左键 | 解锁炸弹后，按 G 取出，再点左键投掷；投出前可再按 G 收起。 |
| V，然后按住鼠标左键 | 解锁钻机后，按 V 切换钻机，按住左键持续钻挖，松开后回充能量。 |

第一次进入矿工卧室时，先找到矿镐和喷气背包，靠近后按 E 拾取。挖开出口，再用背包飞出竖井，就能展开第一次寻宝。

## 从矿道到奇遇

| 初次出发的矿工卧室 | 从马桶里涌出的小黄鸭 |
| --- | --- |
| ![矿工卧室里的矿镐、喷气背包与木箱](Docs/ReadmeImages/starting-room.png) | ![成群的小黄鸭从云上的马桶里飞出](Docs/ReadmeImages/ducks.png) |

| 实机画面 · 挖出铜矿后，对准矿石按 E 拾取 | 实机画面 · 钻出矿道，抬头面对巨人 |
| --- | --- |
| ![准星指向岩壁里刚露出的铜矿，旁边出现 E 键提示](output/steam-store-kit-5506030-20261028/07_实机截图/01_mining_gold_2560x1440.png) | ![玩家仰视巨人和高大的桌椅，手里仍握着矿镐](output/steam-store-kit-5506030-20261028/07_实机截图/05_giant_room_2560x1440.png) |

## 团队贡献

| 成员 | 分工与代表成果 |
| --- | --- |
| Ziyi Lin | 项目管理、玩法整合与优化。负责收藏系统、巨人卡牌房和结局玩法，将各段体验串入主流程。 |
| Yilang Shen | 负责挖掘系统、电脑房和博物馆玩法，包括从矿道探索到房间内互动的体验。 |
| Weiyu Huang | 游戏程序、音乐与音效、移动端适配。负责将游戏交互移植到 Android 触屏设备。 |
| Hongfan Chen | 负责游戏美术，为矿道、藏品和怪诞奇遇建立视觉风格。 |

## 课程评估材料

| 想了解什么 | 材料 |
| --- | --- |
| 团队怎样讨论、分工和调整计划 | [飞书讨论记录](https://ccnpq9hbxmkm.feishu.cn/wiki/FHx0wPaVmifEWrkAeKOccrf5nKd) · [讨论记录 PDF](Discussion%20Records.pdf) |
| 美术和程序需求怎样拆分、跟进 | [飞书需求列表](https://ccnpq9hbxmkm.feishu.cn/wiki/S0olwMfsOiG6a4kFvcjc5ub6nGh) · [需求列表 Excel](Requirement%20List.xlsx) |
| 玩家遇到了什么，团队怎样修改 | [Playtest and Feedback](Playtest-and-Feedback.md)，包含线下试玩、线上玩家反馈、截图及英文翻译。 |
| 技术实现与音频来源 | [主关卡说明](Docs/Guides/README_MainGame.md) · [项目技术索引](PROJECT_INDEX.md) · [音频来源与许可](Docs/MainGameAudioResources.md) |

飞书页面如需访问口令，可直接打开同一行的仓库附件。

## 从源码运行 · Windows

开发环境使用 **Unreal Engine 5.8.2**、Visual Studio 2022（安装「使用 C++ 的游戏开发」、MSVC 工具链和 Windows SDK）、Git 和 Git LFS。关卡、模型等大型资源由 LFS 管理。工程依赖列在 [BrainMining.uproject](BrainMining.uproject)；编辑器需要引擎随附的 AllToolsets 和 ModelContextProtocol，仓库内另附项目插件。

在 PowerShell 中克隆工程并取回资源：

```powershell
git lfs install
git clone https://github.com/sd5913/BrainMining.git
Set-Location BrainMining
git lfs pull
git lfs fsck
```

关闭已打开的 Unreal Editor，把下面的引擎路径改为本机安装目录。编译成功后启动主关卡：

```powershell
$env:UE_ENGINE_ROOT = 'C:\UE_5.8'
powershell -NoProfile -ExecutionPolicy Bypass -File .\Scripts\Build_Safe.ps1 -EngineRoot $env:UE_ENGINE_ROOT
if ($LASTEXITCODE -ne 0) { throw 'BrainMiningEditor build failed.' }
.\Play_MainGame.cmd
```

课程试玩的主地图是 `/Game/MainGame/Maps/Lvl_MainGame`。也可在成功编译后打开 `BrainMining.uproject`，进入该地图并点击 **Play**。首次运行需要编译着色器并生成缓存，请预留时间和磁盘空间。[关卡与原型开发文档](Docs/Guides/) · [启动与内存说明](Docs/StartupMemory.md)
