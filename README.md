# GemCrush

数据结构综合实训——宝石消消乐游戏（C++17 / Qt 6 Widgets）

![主菜单](docs/screenshots/menu.png)

![游戏界面](docs/screenshots/game.png)

## 玩法与规则

- 左键点击普通宝石选中，再点击上下左右相邻的宝石交换；也可以按住左键拖动一格。再次点击同一格取消选择。
- 相邻异色普通宝石的交换如果形成横向或纵向 3 个及以上匹配，则有效：扣 1 步，消除、下落、补充并自动级联；交叉匹配去重后只计分一次。
- 相邻异色普通宝石的交换如果没有形成匹配，则无效：扣 1 步，棋盘和分数不变，界面播放往返动画并恢复。
- 越界、非相邻、同格、空格、炸弹、同色输入不扣步。
- 四连及以上会清掉对应整行/整列；T 形、十字形会生成炸弹；炸弹可点击引爆（不扣步），并触发周围连爆。
- 每轮得分 = 本轮消除的普通宝石数 × 10 × 轮次。
- 步数用完后场上还有炸弹时进入“只能点击炸弹”状态，否则判负；达到目标即过关。
- 死局会自动重排；五关连续闯关；过关后自动切到下一关。
- 主菜单、游戏说明、暂停菜单、胜负结算界面由 GUI 提供。P 暂停/继续，R 重开当前关，Esc 退出。

## 目录

| 目录 | 内容 |
|---|---|
| `core/` | 棋盘、匹配、消除、下落、炸弹、关卡与游戏阶段机 |
| `gui/` | 主窗口、棋盘控件、宝石/消除渲染与主题；接口契约见 [gui/README.md](gui/README.md) |
| `controller/` | 正式前后端控制器 `GameController` 与集成冒烟测试；对接说明见 [docs/GUI_INTEGRATION.md](docs/GUI_INTEGRATION.md) |
| `examples/` | 可玩参考实现 `GuiIntegrationExample.cpp` |
| `console/` | 控制台自动化测试与交互演示 |
| `data/` | 五关配置 `levels.txt` |
| `docs/` | GUI 对接指南、测试记录与截图、原始测试日志 |

核心数据结构对应关系：二维数组保存棋盘；顺序表 `SqList` 保存匹配线段；循环队列 `CirQueue` 保存待消除/连锁爆炸位置；顺序栈 `SqStack` 用于按列下落；这些实现位于 `core/DataStructure.h`。

## 构建与运行

环境要求：Qt 6.11.2 Widgets、配套 MinGW 13.1、CMake 3.30.5，按 C++17 构建。完整的环境设置步骤和控件接口见 [gui/README.md](gui/README.md) 与 [docs/GUI_INTEGRATION.md](docs/GUI_INTEGRATION.md)。

```powershell
$qt='C:/Tools/Qt/6.11.2/mingw_64'
$mingw='C:/Tools/Qt/Tools/mingw1310_64/bin'
$cmake='C:/Tools/Qt/Tools/CMake_64/bin/cmake.exe'
$env:Path="$mingw;$qt/bin;$env:Path"
$options = @('-G', 'MinGW Makefiles', "-DCMAKE_CXX_COMPILER=$mingw/g++.exe", "-DCMAKE_MAKE_PROGRAM=$mingw/mingw32-make.exe", '-DCMAKE_BUILD_TYPE=Release')

& $cmake -S . -B build @options "-DCMAKE_PREFIX_PATH=$qt"
& $cmake --build build --parallel 4
.\build\GemCrushGui.exe
```

- 正式 GUI 入口是 `gui/main.cpp`，创建 `Game`、`MainWindow` 和 `GameController` 后显示主菜单。
- 构建产物：`GemCrushGui.exe`（正式游戏）、`GemCrushConsole.exe`（控制台测试）、`GemCrushGuiSmoke.exe`（集成冒烟测试）。
- `GuiIntegrationExample` 是可选的参考实现，配置时加 `-DGEMCRUSH_BUILD_GUI_EXAMPLE=ON` 才会构建。
- 只构建控制台时加 `-DGEMCRUSH_BUILD_GUI=OFF` 并去掉 `-DCMAKE_PREFIX_PATH`。
- 构建时会把 `data/levels.txt` 复制到可执行文件同级的 `data/` 目录；正式控制器按可执行文件位置加载关卡。

## 测试

控制台测试（在 `build` 目录运行 `GemCrushConsole.exe`，按菜单编号选择）：

| 菜单 | 内容 | 用例数 |
|---|---|---|
| 8 | Match 全部测试 | 38 |
| 11 | Eliminate 全部测试 | 12 |
| 13 | Game 全部测试 | 15 |
| 14 | 级联回放 | 1 |
| 16 | 特殊消除与炸弹 | 17 |
| 17 | 零步炸弹 | 10 |
| 18 | 关卡文件与重试 | 8 |
| 19 | 五关通关 | 16 |

合计 **117 项**。其中 Game 测试包含本分支新增的“无效交换扣一步并停在 CHECKING 再结算”用例。

GUI 集成冒烟测试：

```powershell
$env:QT_QPA_PLATFORM='offscreen'
.\build\GemCrushGuiSmoke.exe play
```

它验证菜单开始游戏、有效交换、无效交换扣步与回退、暂停/恢复、重新开始、返回菜单，以及固定种子下自动打完第一关并自动进入第二关。当前结果是 23 项 PASS、0 FAIL；自动通关（seed 2026）为 8 次操作、剩余 12 步、得分 1270，与控制台 `testCampaign` 的固定种子结果一致。详细结果和原始日志在 [docs/测试记录.md](docs/测试记录.md) 与 [docs/测试日志/](docs/测试日志/)。

## 规则变更说明

“无效交换也扣除一步”是集成阶段按团队约定在后端完成的：

- 修改 `core/Game.cpp` 的 `Game::moveGem()`：相邻异色普通宝石的交换尝试先扣步；未形成匹配时返回 `false` 并进入 `CHECKING`，由阶段机完成胜负/死局检查。越界、非相邻、空格、炸弹、同色输入不扣步。
- 同步修改 `console/main.cpp` 中对应的自动测试和交互提示；原来“Invalid move is free”的用例改为“Invalid move costs one step”。
- GUI 不自行改步数，只读取 `Game::getStep()`；具体时序在 [docs/GUI_INTEGRATION.md](docs/GUI_INTEGRATION.md) 第 4 节。

## 文档

- [docs/GUI_INTEGRATION.md](docs/GUI_INTEGRATION.md)：GUI 接口、对象所有权、输入与动画交接、暂停/恢复/结算流程。
- [docs/测试记录.md](docs/测试记录.md)：集成阶段的测试环境、结果、覆盖范围和待人工复核项。
- [gui/README.md](gui/README.md)：Qt 构建环境和控件接口契约。
