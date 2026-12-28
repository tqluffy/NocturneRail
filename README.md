# 无灯线 · Nocturne Rail

太阳已经消失了。只要列车还在前进，人类就还有希望。但请记住，停车之后，重新清点乘客。

Windows x64 单机像素生存游戏。v0.1.9 为可以从发车玩到结局的首条线路开发版。完整长篇仍在开发。

[内测下载与版本记录](https://github.com/tqluffy/NocturneRail/releases) · 选择带 win64 字样的压缩包。

## 运行

- 本地开发包位于 .output/NocturneRail/NocturneRail.exe。还可解压 .output/NocturneRail-v0.1.9-win64.zip。保留同目录 night.pcm。
- [中文操作](docs/PLAY-zh-CN.txt) · [English](docs/PLAY-en.txt)
- 本轮开发不做跨版本存档迁移，请新开行程。默认将游戏数据写入 %LOCALAPPDATA%\NocturneRail。启动参数 --portable 使用程序旁的 saves 目录。
- 无需安装游戏引擎，没有遥测、广告、联网或外部链接跳转。关于作者页支持复制地址。
- [开发进度](docs/进度.md) · [游戏更新](docs/更新.md) · [技术与存档](docs/技术.md) · [游戏设计](docs/设计.md) · [验证记录](docs/验证.md)
- **以下内容有剧透** [世界与剧情](docs/世界与剧情-剧透.md) · [路线及结局攻略](docs/攻略-剧透.md)

## 夜班候诊室

- 首站接人后可以用 4 个零件加挂隔离车。重号票出现时，选择分室留观即可暂缓判断。隔离车也可用来安排一名乘客休养和一名同伴陪护。
- 在绯林哨所或冻湖中继的地面寻找蓝十字。进入候诊室后用手电引路，红光巡检时关灯。病历可以带回隔离车。
- 过了危险区，在自动驾驶下看到快进提示时按住 M，松开恢复原速。线路事件不会被跳过。

## 车顶来信

- 新玩家选「开始行程」即可登上车顶。按住 D 向右跑，空格越过线圈，靠近黑索后按住 J。到两根拉杆旁用 E 做决定。M 可以跳过序章。
- 有可用存档时首项显示可继续的档位。要新开、选档或更换难度，请用「选档与模式」。
- 首程注意调速信号和客车的敲窗声。首站扳动高台道岔后，再按 E 可进入倒悬车厢。直接按 M 也能返车继续行程。

## 绯林旧苗圃与种植车

- 灰港按 Tab → 列车编组与供电 → 加挂车厢，花 4 零件挂上种植车。选中种植车进入「种植与派工」。行驶中保持供电，车内作物随里程生长。
- 第二站选择绯林哨所，接方禾上车。高台通车后再按 E 前往旧苗圃。可以带随行者帮忙，也能独自挑战。去下层泵房寻找方禾妹妹留下的线索。

## 白潮冰原

第二站选冻湖中继，扳动右侧高台开关后再按 E。越过冰缝、点亮暖灯，护送吊舱回西站。下层仍能进入沉城泵房。

## 枢纽与分车

- 故事模式到零号调度后，在选线里前往中央枢纽。走联络线可接回未去过的站点的乘客。由枢纽进入断脊隧道前，检查谁在后半列、哪节车装着口粮。
- 灰港停车时按 Tab 进入司机履历。高台上的救援箱可以当场拆封，也可以加重列车换取下站补给。
- 乘客名册里的「合班」表示两人有共同的计划。合班期间会空出两个岗位。可以在「交谈与心愿」里安排同伴共餐。

## 南线入口

在绯林或冻湖结束探索后可选盐海水塔，北线完成回声隧道后也可去水塔。选择月蚀乐园再回到零号台。Tab → 调度电台、冷却水与供水。两节新车允许在第一站就开始建设。

## 东线入口

在故事模式到达零号调度台后，选择灰隼驻地，再选择昼相所地下层。北线可选。驻地之前留出两份零件，或安排秦砾做本职。终端仍有直达路线。按 Tab 打开战斗手册。

## 从源码构建

在项目目录的 PowerShell 7 终端运行。MSVC x64、Windows SDK 和 Visual Studio 的 CMake / Ninja 组件须可用。编译不依赖 Python、FFmpeg 或其他游戏仓库。

```powershell
pwsh -NoProfile -File scripts/build.ps1
pwsh -NoProfile -File scripts/window-test.ps1
pwsh -NoProfile -File scripts/package.ps1
& ./.output/NocturneRail/NocturneRail.exe --portable
```

构建脚本优先检测 VS 安装实例，本机也支持显式传入 -VsRoot 'F:\Microsoft Visual Studio\2022\Community'。默认在 .build/x64-Release 生成游戏与独立测试目标，执行 CTest。若 X 盘已占用，构建路径会追加实际临时盘符，其他脚本可用 -Build 指定目录名。快速编译可加 -NoLto。本项目独立维护 Git 历史。内测版本以带 alpha 后缀的标签标记。

## 游戏资源

- 画面由 src/scene.cpp、world.cpp、sprites.cpp、hud.cpp 和 ui.cpp 实时绘制。图标由 scripts/icon.ps1 写出。交互音效和列车声见 src/audio.cpp。assets/night.pcm 是 Sound 生成的原创器乐段，经淡入淡出后转为 32 kHz 双声道有符号 16 位小端。源码仓库包含游戏运行所需资源。
- 作者 风风风风风子 · support@zhtianqi.cn · https://zhtianqi.cn · https://github.com/tqluffy/NocturneRail
