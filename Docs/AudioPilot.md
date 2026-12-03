# 第一版音乐与音效接入

2026-10-15 接入，2026-10-16 完成编译与自动化验证。目标是先验证挖矿手感、移动反馈和轻量探索音乐。采用 Kenney、rubberduck 的 CC0 音效以及 Kevin MacLeod 的《Dreamy Flashback》（CC BY 4.0）。

当前 P0/P1 操作、素材和验证说明以 `Docs/AudioP1.md` 为准。以下保留首轮接入记录。

## 首轮验证状态

- 已下载、处理并导入 33 个 SoundWave，位于 `/Game/Audio/Pilot`；导入报告为 `Saved/AudioPilotImport.json`。
- 所有源 WAV 为 48 kHz / 16-bit PCM，32 个单声道音效、1 个双声道音乐；独立文件无数字削波。音乐处理后的时长约 123.62 秒。
- 角色组件、挖掘事件、升级界面反馈和打包目录设置已经写入源代码。
- 2026-10-16 可用内存恢复后，使用 `Build_Safe.ps1` 完成 Editor Development 编译；首轮 22 个步骤成功，地图名称修正及运行时测试补充后的增量构建 5 个步骤成功。当前二进制已包含本轮音频组件，可以通过现有 `Scripts/Launchers/Play_Main.cmd` 开始试听。
- 4 项自动化测试全部通过，0 失败、0 警告、0 未运行，报告：`Saved/Automation/AudioPilot/index.json`。覆盖有效接触与同步破碎顺序、异步最终切割提交/取消/重置、33 个资源的加载/声道/循环标记/时长、游戏实际 Blueprint 角色继承音频组件、矿区/办公室/结局切换、音频关闭、失去角色控制及组件退出清理。
- 测试在 Entry 空地图及小型测试世界中使用 `-nullrhi -nosound` 执行，验证资源与运行逻辑，不代表已完成真实扬声器输出、全流程画面同步或听感验收。未进行完整地图压力测试或打包。
- 首次自动化启动因额外的 `-NoShaderCompile` 参数在执行用例前触发引擎初始化崩溃；移除该参数后测试正常完成。安全测试入口已修正，并检查报告更新时间，避免把旧报告误报为本次成功。
- 导入脚本输出 `AUDIO_PILOT_IMPORT_OK: 33`，资产文件和报告均已保存。UE 命令行进程仍以 1 退出，原因是项目原有 CDO 构造阶段的 `GEngine not initialized` 物理材质错误；这次导入使用修改前的项目二进制，不能把该退出码当作音频导入失败，也不能当作运行验证通过。
- `Saved/AudioPilotPreview.wav` 为 24 秒离线混音预览：音乐、脚步、三轮挥镐/挖击/破碎/金币、界面开关与升级确认。峰值约 0.561，无数字削波。它不是游戏录音，也不验证运行时触发。

## 本轮接入范围

| 场景 | 触发和处理 | 资源数量 |
| --- | --- | ---: |
| 挥镐 | 实际挖掘尝试；空挥也播放；钻头模式不播放镐声 | 3 |
| 第一击 | 有效岩面接触，播放轻挖击 | 5 |
| 后续挖击 | 同一受损区域的后续阶段，增加碎屑层 | 5 |
| 完整破碎 | 最终阶段的地形修改真正提交后播放；提交排队时不提前播放；重置不播放 | 3 |
| 地面行走 | 矿区、办公室、博物馆内，根据实际地面位移累计触发；静止、飞行、传送和交互界面不累计 | 5 |
| 落地 | 从空中回到地面且此前下降速度足够大时触发 | 1 |
| 金币入账 | 钱包实际增加余额；120 ms 限流，避免碎晶同时入账叠音 | 1 |
| 升级面板 | 按住/松开 Tab 导致面板实际开关时播放 | 2 |
| 主流程升级 | Hall 的购买流程返回成功或失败时播放；按钮被禁用时没有购买请求，也不会播放失败音 | 2 |
| 探索音乐 | Hall 当前区域为 Mining 时淡入；离开矿区淡出停止，回到矿区从头播放 | 1 |
| 木地板脚步 | 已导入备用，本轮未自动分配给房间 | 5 |

首轮有 33 个资源；2026-10-16 的 P0/P1 扩展到 47 个，详见 `Docs/AudioP1.md`。5 个木地板变体仍为备用。脚步暂未按物理材质识别；玩家动作音采用第一人称 2D 播放，新增炸弹采用空间化播放。短音效最多同时播放 8 个，变体避免连续重复，并有 ±4% 音高变化。音乐与持续工具声使用独立组件。

音乐默认相对音量 0.12，音效相对总量 0.7，再乘以各类事件音量及 F8 中的全局混音设置。音乐已做 3 秒首尾交叠，音乐乐句衔接、音色适配和实际响度仍需听感验收。挥镐目前使用轻刀划动/衣物声作试听替代，并非竹镐专门录音。

连续主流程通过 `AMiningExhibitHall::AreaKind` 判断当前区域；无 Hall 时仅 `Lvl_ExternalMining_Demo` 采用矿区音乐。Journey/回声通道/巨人房和结局暂不加入本轮脚步与探索音乐，保留已有房间声音设计。

## 编译后试玩

1. 保存并关闭 UE 编辑器，释放内存至至少 6 GB 空闲。
2. 在项目根目录运行 `powershell.exe -NoProfile -ExecutionPolicy Bypass -File Scripts/Build_Safe.ps1`。
3. 如需重复验证，构建成功后运行 `powershell.exe -NoProfile -ExecutionPolicy Bypass -File Scripts/AudioPilot_Safe.ps1 -Mode Test`。仅加载 Entry 空地图及小型测试世界，测试资产、同步挖掘事件、异步提交与取消、音乐区域切换和清理，报告在 `Saved/Automation/AudioPilot`。本次构建与这 4 项测试已经完成。
4. 从项目已有 `Scripts/Launchers/Play_Main.cmd` 进入主流程。先听第一矿区的行走、连续三击、矿物入账，再按住/松开 Tab，购买升级，走进办公室检查音乐淡出。
5. 重点听：持续挖矿是否刺耳、轻重击是否分明、破碎是否与画面同步、金币是否过密、离开矿区后音乐是否停下、音乐循环处是否自然。

开发控制台可使用：

| 命令 | 用途 |
| --- | --- |
| `bm.Audio.MusicVolume 0.10` | 降低探索音乐 |
| `bm.Audio.SFXVolume 0.50` | 降低音效 |
| `bm.Audio.MusicVolume 0` | 只关本轮背景音乐 |
| `bm.Audio.Enabled 0` | 停止本轮新音效，音乐淡出；已触发的短音效自然结束 |
| `bm.Audio.Enabled 1` | 重新开启本轮音频 |

这些开关只控制本轮组件，不控制既有房间的声音；当前只在本次运行生效。

## 来源与署名

源录音保存在 `SourceAssets/AudioPilot/Originals`，原始 Kenney 授权与署名保存在 `SourceAssets/AudioPilot/Licenses`；`manifest.json` 对每个 WAV 记录来源网址、作者、许可、处理方式、时长、声道、峰值与 SHA-256。

升级面板底部显示音乐标题、作者、来源、CC BY 4.0 链接和修改说明。`Content/AudioPilotCredits/CREDITS.txt` 已加入打包时的外置说明目录；音频目录已加入 AlwaysCook。尚未执行整包 Cook/打包验证。

## 重新处理与导入

一般调音只需调整组件中的事件音量，无需重新下载。重新处理需要 Python、numpy、soundfile；本机 soundfile 位于 `Saved/AudioPilotTools`。准备脚本读取 `Saved/AudioPilotDownloads` 内的四个源压缩包和音乐 MP3，生成选中的源文件、WAV 和清单，不自动联网。原下载缓存不纳入版本控制。

完整重做请先运行 `Scripts/prepare_audio_pilot.py`，再运行 `Scripts/prepare_audio_tools.py`，最后用 `Scripts/AudioPilot_Safe.ps1 -Mode Import` 导入。当前导入器保存 47 个 Pilot 资产、混音资产，并更新现有音频分类，不保存关卡。命令行如出现已知 CDO 物理材质启动错误，封装脚本会核对新生成的完成标记和报告；其他错误仍然失败。

后续 P0/P1 已补齐钻机、喷气背包、炸弹、成功领取反馈和统一音量设置，详见 `Docs/AudioP1.md`。专项房间新增音效仍属于后续范围；既有房间和结局声音已纳入全局混音。
