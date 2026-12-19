#pragma once

#include <QObject>
#include <QTimer>
#include <functional>

#include "MainWindow.h"
#include "BoardWidget.h"

class Game;
class QShortcut;

// 正式的前后端对接控制器：连接 MainWindow / BoardWidget 与 Game。
// 构造顺序要求：先 Game，再 MainWindow，最后 GameController；控制器先析构，
// 保证窗口销毁前 BoardWidget 引用的棋盘一直有效。
class GameController : public QObject
{
    Q_OBJECT
public:
    explicit GameController(Game& game, MainWindow& window, QObject* parent = nullptr);
    ~GameController() override;

    // 与 MainWindow 的信号连接；公开出来也方便正式入口之外的测试直接调用。
    void startGame();
    void returnToMenu();
    void restartLevel();
    void pauseGame();
    void resumeGame();
    void togglePause();

private:
    using Mode = BoardWidget::InputMode;
    using Swap = BoardWidget::SwapMode;
    static constexpr int delay = 1500;

    Mode allowed() const;
    bool ready() const;
    bool settled() const;
    bool frozen() const;
    void refresh();
    void clearSession();
    void enterLevel();
    void captureTargets();
    void play(std::function<bool()> request);
    void advance();
    void onSwapRequested(Position a, Position b);
    void onBombClicked(Position p);
    void onSwapAnimationFinished();
    void onAnimationsPausedChanged(bool paused);

    Game& g_;
    MainWindow& window_;
    BoardWidget& w_;
    QTimer transition_;
    int remaining_ = delay;
    MainWindow::Targets initial_{};
    bool menu_ = true;
    bool manual_ = false;
    bool resetting_ = false;
    unsigned generation_ = 0;
    std::function<bool()> pending_;
};
