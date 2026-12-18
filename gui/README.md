# GemCrush GUI

在项目根目录打开 PowerShell。以下命令使用 Qt 6.11.2 Widgets、配套的 MinGW 13.1 和 CMake 3.30.5，按 C++17 构建。其他机器请调整前三个路径。PATH 仅在当前会话生效。

## 环境准备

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
```

两个程序都链接静态库 GemCrushCore。GUI 打开标题为 GemCrush 的主窗口，显示由 Board::initBoard() 初始化的只读棋盘。缩放窗口不会重新生成棋盘。新开终端时先重新执行环境准备，以便加载 Qt 和 MinGW 运行库。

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
- 此阶段不处理炸弹操作。信号尚未连接后端交换流程，宝石位置保持不变。可在调试器中对 `emit swapRequested` 设置断点查看起点和终点。
