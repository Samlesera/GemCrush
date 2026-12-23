# GemCrush GUI

GUI 模块已完成，正式 GameController 已在 `controller/` 对接，正式入口为 `gui/main.cpp`。先读[中文交接指南](../docs/GUI_INTEGRATION.md)，再看[完整可玩示例](../examples/GuiIntegrationExample.cpp)。

- 默认目标 `GemCrushGui` 从主菜单开始完整对局：主界面、游戏说明、暂停、胜负结算、自动切关和炸弹操作都已接入。
- 可选目标 `GuiIntegrationExample` 是与正式控制器对应的可玩参考实现，构建命令见交接指南。
- 当前后端规则：只有有效交换扣 1 步；无效交换、越界、非相邻、同格、空格、炸弹、同色输入都不扣步。界面只读取 `Game::getStep()`，不自行扣步或补步。

在项目根目录打开 PowerShell。以下命令使用 Qt 6.11.2 Widgets、配套的 MinGW 13.1 和 CMake 3.30.5，按 C++17 构建。其他机器请调整前三个路径。PATH 仅在当前会话生效。

## 环境准备

GUI、集成冒烟程序和可玩示例需要同一套 Qt 6 Widgets、Multimedia 及匹配的 MinGW。若找不到 Qt6Multimedia，请通过 Qt Maintenance Tool 为对应版本和架构添加 Qt Multimedia，再重新配置。纯控制台构建保持两个 GUI 选项关闭即可。

```powershell
$qt='C:/Tools/Qt/6.11.2/mingw_64'
$mingw='C:/Tools/Qt/Tools/mingw1310_64/bin'
$cmake='C:/Tools/Qt/Tools/CMake_64/bin/cmake.exe'
$env:Path="$mingw;$qt/bin;$env:Path"
$options = @('-G', 'MinGW Makefiles', "-DCMAKE_CXX_COMPILER=$mingw/g++.exe", "-DCMAKE_MAKE_PROGRAM=$mingw/mingw32-make.exe", '-DCMAKE_BUILD_TYPE=Release')
```

## 默认构建和运行

```powershell
& $cmake -S . -B build @options "-DCMAKE_PREFIX_PATH=$qt"
& $cmake --build build --parallel 4
.\build\GemCrushGui.exe
.\build\GemCrushConsole.exe
.\build\GemCrushGuiSmoke.exe play
```

三个程序都链接静态库 GemCrushCore。GUI 打开完整游戏窗口（`Game` + `MainWindow` + `GameController`），从主菜单进入五个关卡；关卡表会在构建时复制到构建目录的 `data/levels.txt`。`GemCrushGuiSmoke` 是自动集成冒烟测试（可加 `play` 自动打第一关）。新开终端时先重新执行环境准备，以便加载 Qt 和 MinGW 运行库。

## 仅构建控制台

执行环境准备后可直接运行以下命令。此模式无需 Qt SDK，可省略 $qt 设置并只将 MinGW 的 bin 加入 PATH。

```powershell
& $cmake -S . -B build-console @options -DGEMCRUSH_BUILD_GUI=OFF
& $cmake --build build-console --parallel 4
.\build-console\GemCrushConsole.exe
```

控制台输入 2 运行棋盘测试，输入 0 退出。切换编译器时请使用新的构建目录，避免沿用缓存。

## M3.1 鼠标交互

- 悬停提亮格子背景。左键点击普通宝石选中，再次点击取消。点击不相邻的普通宝石可转移选择。
- 连续点击相邻普通宝石，或从普通宝石按住左键沿主方向拖动至少一格边长的 20% 后松开，控件发出一次 `swapRequested(Position from, Position to)`。长拖动只指向相邻一格，水平和竖直位移相等时取消。
- 点击棋盘外部或空格清除选择。拖出棋盘会取消本次手势。窗口失焦会清除交互状态。
- 炸弹点击见 M4.7。正式入口（`gui/main.cpp` + `GameController`）已经连接后端，输入会驱动真实对局。

## M3.2 交换动画

控件只发出输入意图。正式入口由 `controller/GameController` 接收信号并调用后端；外部控制器在 GUI 线程调用
`playSwap(from, to, first, second, mode)`，传入交换前的两个位置及其原始宝石类型。
返回值仅说明动画是否启动。暂停、忙碌或坐标不相邻时返回 false，不排队。

- `SwapMode::Forward` 从原位移动到对方位置。收到 `swapAnimationFinished()` 后，终帧和输入锁保留。控制器应在真实棋盘可供显示时调用 `releaseSwapFrame()`，交还绘制并解锁。若棋盘未改变，释放后会显示原布局。
- `SwapMode::Reverse` 使用同一组原始参数，从对方位置沿原路径返回。
- `SwapMode::RoundTrip` 正向播放、停顿、再返回。后两种模式在完成通知前自动交还棋盘。
- `swapBusy()` 包含正向终帧等待期。`cancelSwap()` 可中断或释放等待，隐藏控件保留终帧或播放进度。中断不发送完成通知。单纯失焦时播放继续。

完成通知只表示视觉播放结束。是否交换、回退和更新数据由外部后端流程决定。若需从正向终帧接续反向，可在同一 GUI 线程回调中先释放终帧，再立即用同一组参数启动 Reverse，中间不强制重绘。

## M4.0 公共动画与输入接口

`BoardWidget(const Board& board, QWidget* parent = nullptr)` 借用真实棋盘。调用方须让棋盘对象比控件活得更久，并在 GUI 线程调用以下接口。控件只读访问该棋盘。

| 接口 | 约定 |
|---|---|
| `playSwap(from, to, first, second, mode)` | 两个位置须相邻，宝石类型按交换前原位置传入。返回 `true` 表示已开始播放，`false` 表示未启动。请求不排队。 |
| `swapBusy()` | 交换、回退、往返停顿或 Forward 终帧保持期间为 `true`。今后仍只表示交换忙碌。 |
| `animationBusy()` | 任一主要棋盘动画播放或保持画面时为 `true`。悬停单独运行时为 `false`。 |
| `setInputEnabled(enabled)` | 默认启用。实际允许输入需同时满足外部启用、控件可见且启用、未暂停与主要动画空闲。禁用会清除按下、拖动、选中和悬停，仍可由外部发起动画。 |
| `releaseSwapFrame()` | 仅释放 Forward 的保持帧，随后绘制真实棋盘。 |
| `cancelSwap()` | 停止当前交换或释放其保持帧。 |
| `cancelAllAnimations()` | 清除主要动画、保持帧、悬停和鼠标交互状态，可重复调用。 |

正常播放结束时发送一次 `swapAnimationFinished()`。Forward 在发信号前进入保持状态，Reverse 和 RoundTrip 在发信号前回到空闲。取消不发完成信号，且取消和正常完成均保留外部输入开关。

典型交接顺序是先按需要调用 `setInputEnabled(false)`，再调用 `playSwap(..., SwapMode::Forward)` 并检查返回值。收到完成信号且真实棋盘已准备好显示后，调用 `releaseSwapFrame()`。外部流程允许玩家操作时再调用 `setInputEnabled(true)`。完成槽可同步交接、取消或启动下一段动画。

## 快照动画

| 快照接口 | 对应完成信号 | 状态 |
|---|---|---|
| `playElimination(const Board& before, const Board& after)` | `eliminationAnimationFinished()` | 碎裂、光束、炸弹生成与连锁爆炸 |
| `playFalling(const Board& before, const Board& after)` | `fallingAnimationFinished()` | M4.2 已实现 |
| `playFilling(const Board& before, const Board& after)` | `fillingAnimationFinished()` | M4.3 已实现 |

`before` 和 `after` 是阶段前后的独立快照，只需在调用期间有效。请在真实棋盘完成消除后、下一次重绘前调用 `playElimination(before, after)`，并让真实棋盘保持消除后的布局直到交接。控件只复制变化位置和原宝石类型。

### 消除、光束、炸弹生成与爆炸

每次 ELIMINATING 只调用一次 `playElimination(before, after)`，位置和类型以快照为准。

| 快照变化 | 表现 |
|---|---|
| 普通宝石 → EMPTY | 晶体碎裂，可随光束或爆炸分批触发 |
| 普通宝石 → BOMB | 原宝石激活，碎片向心汇聚，光核中显现炸弹并回弹，合计 500 ms |
| 类型不变 | 保留静态绘制，包括已有炸弹 |
| BOMB → EMPTY | 爆炸及连锁爆炸 |
| 其他不支持的变化 | 输出首个异常坐标及类型，整批拒绝，混合批次也不部分播放 |

暂停、主动画忙碌、无差异或快照不支持时返回 `false`，本次请求不会产生完成通知。暂停时保留待办，恢复后重新检查。快照不支持时由控制器根据真实阶段处理，不能重复执行已完成的消除。

整批时长由实际表现决定，控制器应等待完成信号，不用固定延时。期间 `animationBusy()` 为真、`swapBusy()` 为假。暂停冻结整批，取消清除覆盖层且不发完成信号。两者都保留输入模式及外部输入许可。

正常结束先恢复真实棋盘，再发一次 `eliminationAnimationFinished()`。完成槽可同步保存消除后棋盘作为 `beforeFall`，按后端阶段获取下落和补充快照，调用 `playGravity()`。生成位置不一定是最终落点，无需单独调用生成动画。

### M4.2 下落

在真实棋盘完成下落后、下一次重绘前调用 `playFalling(before, after)`。传入下落前和下落后的独立快照，真实棋盘应保持在下落后、补充前的状态直到交接。控件按列内相对顺序核对目标及顶部空格，只保留移动轨迹。忙碌、无移动或快照不符时返回 `false`，无需等待信号。快照不符时输出首个差异的坐标、预期和实际类型。

所有移动宝石同时开始下落，每颗的加速下落耗时为 `150 × √格数` 毫秒，随后各自播放 70 毫秒落地反馈。播放期间 `animationBusy()` 为真，`swapBusy()` 为假。最后一颗恢复原比例后，控件清理轨迹并发一次 `fallingAnimationFinished()`。可在完成槽内同步接续动画。取消时清理轨迹并跳过完成通知，保留外部输入开关。

### M4.3 补充入场

在真实棋盘完成补充后、下一次重绘前调用 `playFilling(before, after)`。传入下落完成后的棋盘和补充后的棋盘。保持真实棋盘处于补充后状态直至交接。快照只需在调用期间有效。

每列顶部连续的 k 个空格必须全部变为普通宝石，其余格子须保持原值。控件从 after 读取类型，目标行 r 的宝石从视觉行 r − k 入场。整列同时移动 k 格，复用下落的加速与落地反馈，棋盘圆角边界裁剪顶部画面。

### M4.3-R1 组合重力（正式流程推荐）

```cpp
bool playGravity(const Board& beforeFall, const Board& afterFall, const Board& afterFill);
void gravityAnimationFinished(); // Qt signal
```

GameController 在 GUI 线程中按以下顺序交接。三个快照均按值复制。两步逻辑处理与启动播放之间应避免重绘或让出事件循环。

1. 确认阶段为 `FALLING`、控件空闲，禁用玩家输入，保存消除后的 `beforeFall`。
2. 调用一次 `nextStep()` 完成逻辑下落，保存 `afterFall`。
3. 确认下一阶段为 `FILLING`。若阶段不符，停止该交接并核对后端状态。
4. 再调用一次 `nextStep()` 完成逻辑补充，保存 `afterFill`。
5. 调用 `playGravity(beforeFall, afterFall, afterFill)`。原有宝石和新宝石同时运动，中间快照只用于验证和计算轨迹。调用返回后可以释放快照。
6. 返回 true 时保持真实棋盘为补充后的状态，等待一次 `gravityAnimationFinished()`，随后按后端阶段继续。组合播放只发这个完成信号。独立的 `playFalling` 和 `playFilling` 仍分别发送各自的完成信号。

返回 false 时不会收到本次完成信号。若已暂停，先等待恢复。确认无变化后可继续，忙碌时先协调当前动画，快照异常时根据诊断核对数据，避免重复推进已完成的逻辑阶段。中断或重新开始时先撤销本轮等待，调用 `cancelAllAnimations()`，丢弃旧快照并从当前真实棋盘重新同步。隐藏控件仅暂停播放。取消后由控制器按当前阶段决定何时恢复输入。

### 独立动画的交接

交换使用 `playSwap` 和 `swapAnimationFinished`，另外三类使用上表的快照接口及对应信号。返回 true 表示已启动，正常完成时仅发送一次对应信号。忙碌、快照不符或没有可播放变化时返回 false，不排队也不发信号。补充快照不符时会报告首个差异坐标、前后类型和顶部空格数。

除 Forward 保持终帧外，完成信号发出前控件已恢复空闲，可同步启动下一段。调用 `cancelAllAnimations()` 会清除动画与交互状态，恢复真实棋盘显示，跳过被取消动画的完成通知。完成或取消均保留外部输入开关。

## M4.5 动画暂停、恢复与中断

在 GUI 线程调用以下接口。控件首次显示前处于自动暂停状态，建议在首次显示前连接信号。

| 接口 | 契约 |
|---|---|
| `pauseAnimations()` | 设置主动暂停，重复调用不叠加。清除选中、按下、拖动和悬停，保留主要动画进度与绘制数据。 |
| `resumeAnimations()` | 仅撤销主动暂停。控件隐藏或所属窗口最小化时仍暂停。 |
| `animationsPaused()` | 返回整体暂停状态，空闲时也有效。暂停中的动画和 Forward 终帧仍计入 `animationBusy()`。 |
| `animationsPausedChanged(bool paused)` | 仅整体状态切换时发送。先更新状态和时间线，再同步通知。首次正常显示也可能发出 false。 |

Hide 或最小化会自动暂停，重新显示且窗口不再最小化后才解除自动限制。普通失焦只清理临时交互。暂停不会改变外部输入许可。恢复不会释放 Forward 终帧，也不会重发完成信号。显式取消会丢弃进度和保持帧，不发完成通知，不解除任何暂停原因。

### GameController 对接顺序

1. 控制器负责调用 `Game::nextStep()`。主动暂停前先停止接收操作和推进阶段，再调用 `pauseAnimations()`。恢复时调用 `resumeAnimations()`。
2. 暂停时所有 `play…` 请求均返回 false，不排队。保留待播放请求和快照，等待整体恢复。收到恢复通知时重新检查暂停、忙碌和当前流程。已有动画继续等待原完成信号。只有动画间隙确有待办时才恢复调度，先取走待办再调用，避免同步回调重复推进。
3. 已接受的操作若确实无法启动动画，控制器按真实阶段和已执行的步骤恢复。比如确认仍在 SWAPPING 且没有动画占用时，执行一次真实交换并刷新，避免永久等待或重复交换。暂停导致的拒绝不能按故障跳过。
4. 重新开始时先禁用输入，使旧流程回调和待办失效，调用 `cancelAllAnimations()`、`Game::restart()`、`resumeAnimations()`，再刷新棋盘及游戏信息。重启期间忽略恢复通知引起的调度。按 M4.7 的状态表重新设置模式及输入许可。

## M4.7 棋盘输入模式与炸弹点击

通过 `setInputMode(BoardWidget::InputMode mode)` 设置模式，通过 `inputMode() const` 查询。默认模式为 `Normal`。

| Game 状态与阶段 | 模式 | 允许操作 |
|---|---|---|
| PLAYING、WAIT_INPUT 且剩余步数大于零 | Normal | 普通宝石悬停、选择及交换意图，炸弹悬停与单击 |
| BOMB_ONLY、WAIT_INPUT | BombOnly | 仅炸弹悬停与单击，零步仍可操作 |
| WIN、LOSE 或未准备好 | Disabled | 无悬停或操作 |

动画和级联期间控制器用 `setInputEnabled(false)` 锁定输入。外部许可与模式相互独立，切换模式不会解除锁定或取消主动画。模式变化清除旧手势及选择，相同模式重复设置保留当前操作。暂停、主动画和 Forward 终帧保持均阻止输入。只有控件可见且启用、外部许可开启、未暂停、动画空闲时才允许表中操作。

左键从炸弹按下，在同格释放且该格仍为炸弹时发出一次 `bombClicked(Position position)`。任一方向达到拖动阈值后，即使返回原位也不触发。炸弹不会被选中或参与交换。信号发出前已清除选择及按下状态，槽可同步切换模式、锁定输入或启动动画。外部替换棋盘前应先禁用输入，以取消尚未释放的手势。

### GameController 对接顺序

1. 收到 `bombClicked` 后复核真实状态、阶段、输入许可、暂停及动画占用。调用 `game.clickBomb(position)`，被拒绝时不推进阶段。
2. 接受后立即锁定输入。炸弹点击不扣步数，直接进入 ELIMINATING，跳过 SWAPPING、Forward 和 RoundTrip。
3. 确认 ELIMINATING 后保存 `Board before = game.getBoard();`，调用一次 `game.nextStep();`，再保存 `Board after = game.getBoard();`。两份快照均为值副本。
4. 将这对快照交给 `playElimination(before, after)` 播放爆炸及连锁爆炸。完成后继续组合重力、匹配及级联。结算后按实际状态重新选择模式，再决定是否开放输入。

## 消除音效与 Windows 部署

[素材来源及 CC0 授权](assets/audio/README.md)。每个 BoardWidget 创建一个 SoundManager，预加载四个 QSoundEffect。默认音量在 SoundManager.cpp 的 volume 统一调整，当前为 0.45。资源未就绪时跳过当次播放，不阻塞动画。

每次 playElimination 成功启动只播放一段，优先顺序为爆炸、生成炸弹、光束、普通消除。级联的下一批可再次触发。暂停、取消、重启和返回菜单会停止播放，恢复不补播。控制器无需额外触发。

在已执行环境准备及默认构建的 PowerShell 中部署 Release 版：

```powershell
& "$qt/bin/windeployqt.exe" --release --compiler-runtime --no-translations .\build\GemCrushGui.exe
```

分发时保留程序旁的 data/levels.txt、MinGW 运行库、Qt6Multimedia.dll、platforms、multimedia 及部署工具复制的依赖（包括对应版本的 FFmpeg DLL）。WAV 已通过 audio.qrc 嵌入，无需复制音频目录。缺失运行库会影响程序启动，资源加载失败则只影响音效。
