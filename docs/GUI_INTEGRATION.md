# GemCrush GUI 对接指南

正式的前后端控制器已经实现：见 [controller/GameController.h](../controller/GameController.h) 与 [controller/GameController.cpp](../controller/GameController.cpp)，正式入口为 [gui/main.cpp](../gui/main.cpp)。它按本指南和下方的可玩示例整理而成。

先运行[可玩示例](../examples/GuiIntegrationExample.cpp)，再按 `IntegrationExample` 的构造函数 → `advance()` → `refresh()` 阅读。分别看信号如何连接、阶段如何推进、何时恢复玩家输入。示例本身不参与正式入口，保留作参考。

## 1. 构建和运行

在仓库根目录打开 PowerShell。按本机安装位置调整前三项，使用 Qt 配套 MinGW。只修改本次终端的 PATH。

```powershell
$qt='C:/Tools/Qt/6.11.2/mingw_64'
$mingw='C:/Tools/Qt/Tools/mingw1310_64/bin'
$cmake='C:/Tools/Qt/Tools/CMake_64/bin/cmake.exe'
$env:Path="$mingw;$qt/bin;$env:Path"
$options=@('-G','MinGW Makefiles',"-DCMAKE_CXX_COMPILER=$mingw/g++.exe","-DCMAKE_MAKE_PROGRAM=$mingw/mingw32-make.exe",'-DCMAKE_BUILD_TYPE=Release',"-DCMAKE_PREFIX_PATH=$qt")
& $cmake -S . -B build-m53 @options -DGEMCRUSH_BUILD_GUI_EXAMPLE=ON
& $cmake --build build-m53 --target GuiIntegrationExample --parallel 5
.\build-m53\GuiIntegrationExample.exe
```

示例默认关闭。CMake 将关卡表放在可执行文件旁的 `data/levels.txt`。点「开始游戏」进入第一关。P 暂停或恢复，R 重开当前关，Esc 退出。默认构建方法见 [GUI README](../gui/README.md)；正式目标 `GemCrushGui` 已经接入 `controller/GameController`，该示例只作参考。

## 2. 入口与对象所有权

| 文件 | 职责 |
|---|---|
| [gui/main.cpp](../gui/main.cpp) | 正式入口：创建 `Game`、`MainWindow` 和 `GameController`，显示主菜单 |
| [controller/GameController.h](../controller/GameController.h) | 正式前后端控制器：菜单/暂停/重开、交换与炸弹输入、阶段动画接力、自动切关 |
| [MainWindow](../gui/MainWindow.h) | 主界面、信息栏、菜单和结算，拥有 BoardWidget 子控件 |
| [BoardWidget](../gui/BoardWidget.h) | 只读显示棋盘，接收鼠标输入，播放动画 |
| GemRenderer、EliminationRenderer、Theme | 宝石、消除特效及视觉参数，无需控制器直接调用 |
| [Game](../core/Game.h) | 持有棋盘，判定操作、推进阶段、维护步数与关卡 |

正式入口按下面顺序创建对象。先创建的局部对象后析构，窗口销毁前真实棋盘必须一直有效。

```cpp
QApplication app(argc, argv);
std::srand(unsigned(std::time(nullptr)));  // 进程内一次
Game game{Level{}};                       // 占位，开始游戏时加载关卡
MainWindow window(game.getBoard());
GameController controller(game, window);  // 连接窗口和棋盘信号，初始显示主菜单
window.show();
return app.exec();
```

`MainWindow(const Board&, QWidget* parent = nullptr)` 把棋盘交给同样借用引用的 `BoardWidget`。不要传局部棋盘副本或为切关替换 Game 对象。所有界面调用在 GUI 线程执行，连接一次即可。控制器构造时已禁用输入并切到主菜单；`GameController` 必须比 `MainWindow` 和 `Game` 先析构（上面声明的局部变量正好满足）。

## 3. 主窗口与菜单

`boardWidget()` 返回棋盘指针。`showResult(MainWindow::Result)` 切换界面。Menu 为主菜单，Help 为说明，None 显示游戏，Paused 为暂停，Passed 为关卡通过，Failed 和 AllClear 为最终结算。说明与返回、退出游戏已由窗口内部处理。

| MainWindow 信号 | 控制器动作 |
|---|---|
| `startRequested()` | 开始或全部通关后重新游玩。清理旧局，在 WAIT_INPUT 调用 `loadLevels(path)`，成功后进入首关 |
| `pauseRequested()` | 锁输入、暂停动画和倒计时，显示 Paused |
| `resumeRequested()` | 解除主动暂停，按实际阶段恢复 |
| `restartRequested()` | 重开或失败重试。清理旧局，调用 `game.restart()` |
| `menuRequested()` | 清理旧局，若中途离开且未回到 WAIT_INPUT，示例先 restart 再显示 Menu |

每次开始、重开或切关成功后，在首次操作前保存一次初始目标。此后只刷新第二段。

```cpp
MainWindow::Targets initial{};  // 实际保存在控制器成员中
for (int i = RED; i <= GREEN; ++i)
    initial[i] = game.getTarget(GemType(i));

// 每次数据变化后刷新，结算前也要更新分数
window.refreshInfo(game, initial);
board.update();
```

窗口读取 getLevelId、getScore、getStep 和 getTarget。初始为零的颜色不显示，初始非零且剩余为零才打勾。结算只展示本关得分。

## 4. 输入与交换

通过 `setInputMode(mode)` 选择操作，`inputMode()` 查询。另用 `setInputEnabled(false)` 锁定玩家操作，锁定期间仍可播放动画。

| 后端状态 | BoardWidget::InputMode |
|---|---|
| WAIT_INPUT 且 PLAYING，步数大于零 | Normal，可交换和点炸弹 |
| WAIT_INPUT 且 BOMB_ONLY | BombOnly，零步仍可点炸弹 |
| WIN、LOSE 或未就绪 | Disabled，或保持外部输入锁 |

菜单、重置、待播放、暂停、动画和级联时保持锁定。收到信号再次检查状态，参见 `allowed()` 和 `ready()`。

**步数交接**：`game.moveGem(from, to)` 返回时，步数已由后端结算。GameController 收到交换请求和动画完成信号时都不额外扣步或补步。无效交换播放 RoundTrip 后，剩余步数应与操作前一致。

1. 收到 `swapRequested(Position from, Position to)`，确认 Normal 且就绪。锁输入，读取交换前的两个 GemType，再调用一次 `game.moveGem(from,to)`。
2. 返回 true 时后端进入 SWAPPING。调用 `board.playSwap(from,to,first,second,BoardWidget::SwapMode::Forward)`。收到 `swapAnimationFinished()` 后，**先在 SWAPPING 调用一次 game.nextStep() 完成真实交换，再调用 board.releaseSwapFrame()**，随后推进 MATCHING。过早释放会闪回，漏释放会一直忙。
3. 返回 false 时示例用同一组参数播放 RoundTrip，完成后刷新，不执行真实交换。Reverse 可单独从对调位置返回。两种返回动画均自动释放终帧。**当前后端规则**：无效交换不扣步，`Game::moveGem()` 返回 `false` 且阶段保持在 `WAIT_INPUT`；界面只读取 `Game::getStep()`。只有有效交换才扣 1 步。
4. 收到 `bombClicked(Position position)` 时复核就绪状态。若 `game.clickBomb(position)` 返回 false，立即返回。接受后锁输入，直接处理 ELIMINATING，跳过交换。

## 5. 快照和动画接力

`nextStep()` 每次只推进一个后端阶段。MATCHING、CHECKING 各按当前阶段调用，随后重新读 `getPhase()`。遇到以下动画阶段，先复制快照，再推进。不要用引用代替值副本，也不要在推进与播放之间让出事件循环。

```cpp
// ELIMINATING
Board before = game.getBoard();
game.nextStep();
Board after = game.getBoard();
bool started = board.playElimination(before, after);
```

普通碎裂、匹配光束、普通宝石变炸弹、炸弹变空及连锁爆炸都用这一对快照，每批只调用一次。控制器无需判断范围。等待 `eliminationAnimationFinished()` 后再处理下落。

```cpp
// FALLING
Board beforeFall = game.getBoard();
game.nextStep();
Board afterFall = game.getBoard();
// 确认当前阶段为 FILLING，若不符先核对状态
game.nextStep();
Board afterFill = game.getBoard();
bool started = board.playGravity(beforeFall, afterFall, afterFill);
```

原有宝石和新生宝石同时运动，组合播放只发 `gravityAnimationFinished()`。收到后再按真实阶段继续匹配或结算，直至 WAIT_INPUT。独立播放时 `playFalling(beforeFall,afterFall)` 对应 `fallingAnimationFinished()`，`playFilling(afterFall,afterFill)` 对应 `fillingAnimationFinished()`，不要和组合播放重复调用。

## 6. 中断、恢复与结算

- 所有 play 接口返回 true 才等待一次对应完成信号。播放期间保持真实棋盘在该段结束状态。除 Forward 外，完成槽可立即启动下一段。`animationBusy()` 包含全部主动画和保持帧，`swapBusy()` 仅覆盖交换及其保持帧。
- `pauseAnimations()` 和 `resumeAnimations()` 控制主动暂停。隐藏、最小化也会暂停。用 `animationsPaused()` 和 `animationsPausedChanged(bool paused)` 判断整体状态。已有动画等原信号，阶段间暂停则按值保留待办，恢复时先取走再播放。
- 返回 false 不会发完成信号。暂停先等恢复，忙碌先等当前动画。空闲时若启动失败，示例用带局次编号的 `QTimer::singleShot(0, ...)` 重新读取阶段。仍在 SWAPPING 才补做真实交换。已执行的消除或重力不能重做，异常快照应核对来源。
- `cancelSwap()` 只取消交换。`cancelAllAnimations()` 还清除其他动画、保持帧和手势，不发送完成信号，也不解除主动暂停。重启或返回菜单先停切关计时器、递增局次编号、丢弃待办、锁输入，再取消动画。清理期间忽略恢复回调。
- 只有 WAIT_INPUT、无待办且动画空闲时才结算。LOSE 显示 Failed，WIN 且 `isAllClear()` 显示 AllClear。普通 WIN 显示 Passed，单次定时约 1500 ms 后复核状态再调用 `nextLevel()`。暂停或隐藏时保存剩余时间，恢复后继续。成功后重新保存目标、刷新信息和输入模式。
