#include "GameController.h"

#include "BoardWidget.h"
#include "Game.h"
#include "MainWindow.h"

#include <QCoreApplication>
#include <QFile>
#include <QMessageBox>
#include <QShortcut>
#include <QTimer>

#include <utility>

namespace {

QByteArray levelsPath()
{
    return QFile::encodeName(QCoreApplication::applicationDirPath() + QStringLiteral("/data/levels.txt"));
}

} // namespace

GameController::GameController(Game& game, MainWindow& window, QObject* parent)
    : QObject(parent), g_(game), window_(window), w_(*window.boardWidget())
{
    w_.setInputEnabled(false);
    window_.showResult(MainWindow::Result::Menu);
    window_.setWindowTitle(QStringLiteral("GemCrush"));

    connect(&window_, &MainWindow::startRequested, this, &GameController::startGame);
    connect(&window_, &MainWindow::menuRequested, this, &GameController::returnToMenu);
    connect(&window_, &MainWindow::restartRequested, this, &GameController::restartLevel);
    connect(&window_, &MainWindow::pauseRequested, this, &GameController::pauseGame);
    connect(&window_, &MainWindow::resumeRequested, this, &GameController::resumeGame);

    auto key = [this](int code, auto fn) {
        auto* shortcut = new QShortcut(QKeySequence(code), &window_);
        shortcut->setAutoRepeat(false);
        connect(shortcut, &QShortcut::activated, this, fn);
    };
    key(Qt::Key_P, [this] { togglePause(); });
    key(Qt::Key_R, [this] { restartLevel(); });
    key(Qt::Key_Escape, [this] { window_.close(); });

    transition_.setSingleShot(true);
    transition_.setTimerType(Qt::PreciseTimer);
    connect(&transition_, &QTimer::timeout, this, [this] {
        if (!settled() || frozen() || g_.getStatus() != WIN || g_.isAllClear())
            return;
        if (g_.nextLevel()) {
            ++generation_;
            captureTargets();
            refresh();
        }
    });

    connect(&w_, &BoardWidget::swapRequested, this, &GameController::onSwapRequested);
    connect(&w_, &BoardWidget::bombClicked, this, &GameController::onBombClicked);
    connect(&w_, &BoardWidget::swapAnimationFinished, this, &GameController::onSwapAnimationFinished);
    connect(&w_, &BoardWidget::eliminationAnimationFinished, this, &GameController::advance);
    connect(&w_, &BoardWidget::gravityAnimationFinished, this, &GameController::advance);
    connect(&w_, &BoardWidget::animationsPausedChanged, this, &GameController::onAnimationsPausedChanged);

    refresh();
}

GameController::~GameController() = default;

GameController::Mode GameController::allowed() const
{
    if (g_.getPhase() != WAIT_INPUT)
        return Mode::Disabled;
    if (g_.getStatus() == BOMB_ONLY)
        return Mode::BombOnly;
    if (g_.getStatus() == PLAYING && g_.getStep() > 0)
        return Mode::Normal;
    return Mode::Disabled;
}

bool GameController::ready() const
{
    return !menu_ && !resetting_ && !pending_ && !w_.animationsPaused() && !w_.animationBusy()
        && allowed() != Mode::Disabled;
}

bool GameController::settled() const
{
    return !menu_ && !resetting_ && !pending_ && !w_.animationBusy() && g_.getPhase() == WAIT_INPUT;
}

bool GameController::frozen() const
{
    return w_.animationsPaused() || !window_.isVisible() || window_.isMinimized();
}

void GameController::refresh()
{
    if (menu_)
        return;

    if (!w_.animationBusy() && !pending_ && g_.getPhase() == WAIT_INPUT)
        w_.setInputMode(allowed());
    w_.setInputEnabled(ready());
    window_.refreshInfo(g_, initial_);

    using Result = MainWindow::Result;
    Result result = Result::None;
    if (settled()) {
        if (g_.getStatus() == WIN)
            result = g_.isAllClear() ? Result::AllClear : Result::Passed;
        if (g_.getStatus() == LOSE)
            result = Result::Failed;
    }
    window_.showResult(manual_ ? Result::Paused : result);

    // 手动暂停或窗口隐藏时保留切关倒计时。
    if (result != Result::Passed) {
        transition_.stop();
        remaining_ = delay;
    } else if (frozen()) {
        if (transition_.isActive()) {
            remaining_ = qMax(1, transition_.remainingTime());
            transition_.stop();
        }
    } else if (!transition_.isActive()) {
        transition_.start(remaining_);
    }

    QString state;
    if (g_.isAllClear())
        state = QStringLiteral("全部通关");
    else if (g_.getStatus() == WIN)
        state = QStringLiteral("关卡通过！");
    else if (g_.getStatus() == LOSE)
        state = QStringLiteral("失败 · R 重试");
    else if (g_.getStatus() == BOMB_ONLY)
        state = QStringLiteral("仅可点击炸弹");
    if (manual_)
        state = QStringLiteral("已暂停 · P 继续");
    window_.setWindowTitle(state.isEmpty() ? QStringLiteral("GemCrush")
                                           : QStringLiteral("GemCrush  |  ") + state);
    w_.update();
}

void GameController::startGame()
{
    clearSession();
    if (g_.getPhase() != WAIT_INPUT)
        g_.restart();
    if (!g_.loadLevels(levelsPath().constData())) {
        QMessageBox::critical(&window_, QStringLiteral("GemCrush"), QStringLiteral("关卡加载失败"));
        window_.showResult(MainWindow::Result::Menu);
        return;
    }
    enterLevel();
}

void GameController::returnToMenu()
{
    clearSession();
    if (g_.getPhase() != WAIT_INPUT)
        g_.restart();
    window_.showResult(MainWindow::Result::Menu);
    window_.setWindowTitle(QStringLiteral("GemCrush"));
}

void GameController::restartLevel()
{
    if (menu_ || g_.isAllClear())
        return;

    clearSession();
    g_.restart();
    enterLevel();
}

void GameController::pauseGame()
{
    if (menu_ || (settled() && (g_.isAllClear() || g_.getStatus() == LOSE)))
        return;
    if (manual_)
        return;

    manual_ = true;
    w_.pauseAnimations();
    refresh();
}

void GameController::resumeGame()
{
    if (menu_ || !manual_)
        return;

    manual_ = false;
    w_.resumeAnimations();
    refresh();
}

void GameController::togglePause()
{
    if (manual_)
        resumeGame();
    else
        pauseGame();
}

void GameController::clearSession()
{
    menu_ = true;
    transition_.stop();
    remaining_ = delay;
    resetting_ = true;
    // 使上一局已排队的恢复回调失效。
    ++generation_;
    pending_ = {};
    w_.setInputEnabled(false);
    w_.cancelAllAnimations();

    manual_ = false;
    w_.resumeAnimations();
    resetting_ = false;
}

void GameController::enterLevel()
{
    resetting_ = true;
    window_.showResult(MainWindow::Result::None);
    captureTargets();
    menu_ = false;
    resetting_ = false;
    refresh();
}

void GameController::captureTargets()
{
    for (int i = RED; i <= GREEN; ++i)
        initial_[i] = g_.getTarget(GemType(i));
}

void GameController::play(std::function<bool()> request)
{
    if (w_.animationsPaused())
        pending_ = std::move(request);
    else if (!request()) {
        // 启动失败不会收到完成信号。下一轮事件只接续当前局，避免重做已完成的阶段。
        const unsigned turn = generation_;
        QTimer::singleShot(0, this, [this, turn] {
            if (turn == generation_)
                advance();
        });
    }
    refresh();
}

void GameController::advance()
{
    if (resetting_ || w_.animationsPaused() || w_.animationBusy())
        return;
    if (pending_) {
        auto retry = std::move(pending_);
        pending_ = {};
        play(std::move(retry));
        return;
    }
    // 只有 Forward 未启动时才在此补做交换，正常完成已在信号槽中处理。
    if (g_.getPhase() == SWAPPING)
        g_.nextStep();
    if (g_.getPhase() == MATCHING)
        g_.nextStep();
    if (g_.getPhase() == CHECKING)
        g_.nextStep();
    if (g_.getPhase() == ELIMINATING) {
        // 普通消除、炸弹生成和引爆共用同一对阶段快照。
        Board before = g_.getBoard();
        g_.nextStep();
        Board after = g_.getBoard();
        play([this, before, after] { return w_.playElimination(before, after); });
    } else if (g_.getPhase() == FALLING) {
        // 连续推进下落和补充，中间快照只用于计算轨迹。
        Board old = g_.getBoard();
        g_.nextStep();
        Board dropped = g_.getBoard();
        g_.nextStep();
        Board filled = g_.getBoard();
        play([this, old, dropped, filled] { return w_.playGravity(old, dropped, filled); });
    } else {
        refresh();
    }
}

void GameController::onSwapRequested(Position a, Position b)
{
    if (!ready() || w_.inputMode() != Mode::Normal)
        return;

    w_.setInputEnabled(false);
    const GemType x = g_.getGem(a);
    const GemType y = g_.getGem(b);
    const Swap mode = g_.moveGem(a, b) ? Swap::Forward : Swap::RoundTrip;
    play([this, a, b, x, y, mode] {
        return w_.playSwap(a, b, x, y, mode);
    });
}

void GameController::onBombClicked(Position p)
{
    if (!ready() || !g_.clickBomb(p))
        return;

    w_.setInputEnabled(false);
    advance();
}

void GameController::onSwapAnimationFinished()
{
    if (g_.getPhase() == SWAPPING) {
        g_.nextStep();
        // 真实交换已完成，此时才允许控件交还终帧。
        w_.releaseSwapFrame();
    }
    advance();
}

void GameController::onAnimationsPausedChanged(bool paused)
{
    if (menu_ || resetting_)
        return;
    if (!paused && !w_.animationBusy())
        advance();
    else
        refresh();
}
