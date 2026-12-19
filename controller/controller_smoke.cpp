// C 的正式集成冒烟测试：不依赖人工点击，直接驱动 MainWindow / GameController。
// 运行（推荐离屏）：
//   set QT_QPA_PLATFORM=offscreen
//   GemCrushGuiSmoke.exe [截图输出目录] [play]
// 参数顺序不限；play 会额外用固定种子自动打完第一关并验证自动进入第二关。
// 退出码 0 表示全部通过。

#include "BoardWidget.h"
#include "Game.h"
#include "GameController.h"
#include "MainWindow.h"

#include "Board.h"
#include "Match.h"

#include <QApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QFile>
#include <QImage>
#include <QPixmap>
#include <QThread>

#include <cstdio>
#include <cstdlib>

namespace {

int failures = 0;

void check(bool ok, const char* name)
{
    std::printf("[%s] %s\n", ok ? "PASS" : "FAIL", name);
    if (!ok)
        ++failures;
}

bool sameBoard(const Board& a, const Board& b)
{
    for (int row = 0; row < ROW; ++row) {
        for (int col = 0; col < COL; ++col) {
            const Position pos{row, col};
            if (a.getGem(pos) != b.getGem(pos))
                return false;
        }
    }
    return true;
}

bool waitIdle(Game& game, BoardWidget& widget, int timeoutMs)
{
    QElapsedTimer timer;
    timer.start();
    while (timer.elapsed() < timeoutMs) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
        if (game.getPhase() == WAIT_INPUT && !widget.animationBusy())
            return true;
        QThread::msleep(5);
    }
    return false;
}

bool ordinaryGem(GemType type)
{
    return type >= RED && type <= GREEN;
}

bool findSwap(Game& game, Position& a, Position& b)
{
    Match match;
    const Board& board = game.getBoard();
    for (int row = 0; row < ROW; ++row) {
        for (int col = 0; col < COL; ++col) {
            const Position p{row, col};
            if (!ordinaryGem(board.getGem(p)))
                continue;
            for (int down = 0; down < 2; ++down) {
                const Position q{row + (down ? 1 : 0), col + (down ? 0 : 1)};
                if (!board.isValidPosition(q) || !ordinaryGem(board.getGem(q)))
                    continue;
                if (match.canSwap(board, p, q)) {
                    a = p;
                    b = q;
                    return true;
                }
            }
        }
    }
    return false;
}

bool findInvalidSwap(Game& game, Position& a, Position& b)
{
    Match match;
    const Board& board = game.getBoard();
    for (int row = 0; row < ROW; ++row) {
        for (int col = 0; col < COL; ++col) {
            const Position p{row, col};
            const GemType first = board.getGem(p);
            if (!ordinaryGem(first))
                continue;
            for (int down = 0; down < 2; ++down) {
                const Position q{row + (down ? 1 : 0), col + (down ? 0 : 1)};
                if (!board.isValidPosition(q))
                    continue;
                const GemType second = board.getGem(q);
                if (!ordinaryGem(second) || first == second)
                    continue;
                if (!match.canSwap(board, p, q)) {
                    a = p;
                    b = q;
                    return true;
                }
            }
        }
    }
    return false;
}

bool findBomb(Game& game, Position& bomb)
{
    for (int row = 0; row < ROW; ++row) {
        for (int col = 0; col < COL; ++col) {
            const Position pos{row, col};
            if (game.getBoard().getGem(pos) == BOMB) {
                bomb = pos;
                return true;
            }
        }
    }
    return false;
}

// 本机临时 Qt 安装可能缺少 PNG 图像插件，这里直接写 P6 PPM，之后可用 Pillow 转 PNG。
bool savePpm(const QPixmap& pixmap, const QString& path)
{
    const QImage image = pixmap.toImage().convertToFormat(QImage::Format_RGB888);
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly))
        return false;

    const QByteArray header = QByteArray("P6\n") + QByteArray::number(image.width()) + " "
        + QByteArray::number(image.height()) + "\n255\n";
    if (file.write(header) != header.size())
        return false;

    for (int y = 0; y < image.height(); ++y) {
        const uchar* line = image.constScanLine(y);
        if (file.write(reinterpret_cast<const char*>(line), image.width() * 3) != image.width() * 3)
            return false;
    }
    return true;
}

} // namespace

int main(int argc, char** argv)
{
    QApplication app(argc, argv);

    QString shotArg;
    bool doPlay = false;
    for (int i = 1; i < argc; ++i) {
        const QString arg = QString::fromLocal8Bit(argv[i]);
        if (arg == QStringLiteral("play"))
            doPlay = true;
        else if (!arg.isEmpty())
            shotArg = arg;
    }
    if (!shotArg.isEmpty())
        QDir().mkpath(QDir(shotArg).absolutePath());

    std::srand(2026);
    Game game{Level{}};
    MainWindow window(game.getBoard());
    GameController controller(game, window);
    window.show();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 100);

    BoardWidget* board = window.boardWidget();
    check(board != nullptr, "window creates BoardWidget");

    auto saveShot = [&](const QString& name) {
        if (shotArg.isEmpty())
            return;
        const QPixmap shot = window.grab();
        const bool saved = savePpm(shot, QDir(shotArg).filePath(name));
        std::printf("screenshot %s: null=%d saved=%s\n",
                    name.toLocal8Bit().constData(), shot.isNull(), saved ? "yes" : "no");
    };

    check(game.getPhase() == WAIT_INPUT && game.getStatus() == PLAYING, "initial game state is idle");
    saveShot(QStringLiteral("smoke-menu.ppm"));

    window.startRequested();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
    check(game.getLevelId() == 1 && game.getPhase() == WAIT_INPUT && game.getStatus() == PLAYING,
          "startRequested enters level 1");
    check(waitIdle(game, *board, 1500), "level 1 is ready for input");

    Position a{};
    Position b{};
    check(findSwap(game, a, b), "find a valid swap");
    const Board before = game.getBoard();
    const int stepsBefore = game.getStep();
    const int scoreBefore = game.getScore();
    board->swapRequested(a, b);
    check(waitIdle(game, *board, 15000), "valid swap animation chain settles");
    check(game.getStep() == stepsBefore - 1, "valid swap consumes exactly one step");
    check(game.getScore() > scoreBefore, "valid swap scores");
    check(!sameBoard(before, game.getBoard()), "valid swap changes the board");
    saveShot(QStringLiteral("smoke-game.ppm"));

    Position ia{};
    Position ib{};
    check(findInvalidSwap(game, ia, ib), "find an invalid adjacent swap");
    const Board invalidBefore = game.getBoard();
    const int invalidSteps = game.getStep();
    const int invalidScore = game.getScore();
    board->swapRequested(ia, ib);
    check(waitIdle(game, *board, 6000), "invalid swap feedback settles");
    check(game.getStep() == invalidSteps - 1, "invalid swap consumes exactly one step");
    check(game.getScore() == invalidScore && sameBoard(invalidBefore, game.getBoard()),
          "invalid swap keeps score and board");

    window.pauseRequested();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
    check(board->animationsPaused(), "pauseRequested pauses animations");
    window.resumeRequested();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
    check(!board->animationsPaused(), "resumeRequested resumes animations");
    check(waitIdle(game, *board, 1500), "resumed game is ready");

    const int levelOneSteps = 20;
    window.restartRequested();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
    check(game.getPhase() == WAIT_INPUT && game.getStatus() == PLAYING, "restartRequested returns to playing");
    check(game.getLevelId() == 1 && game.getStep() == levelOneSteps && game.getScore() == 0,
          "restartRequested resets score and steps");
    check(waitIdle(game, *board, 1500), "restart leaves input ready");

    window.menuRequested();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
    check(game.getPhase() == WAIT_INPUT, "menuRequested leaves the backend settled");

    if (doPlay) {
        // 与 A 控制台 testCampaign 的固定种子对齐：重新播种并创建独立一局。
        std::srand(2026);
        Game playGame{Level{}};
        MainWindow playWindow(playGame.getBoard());
        GameController playController(playGame, playWindow);
        playWindow.show();
        QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
        playWindow.startRequested();
        QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
        check(playGame.getLevelId() == 1 && playGame.getPhase() == WAIT_INPUT, "auto-play starts at level 1");

        BoardWidget* playBoard = playWindow.boardWidget();
        int actions = 0;
        while (actions < 100 && playGame.getStatus() != WIN && playGame.getStatus() != LOSE) {
            Position bomb{};
            Position ba{};
            Position bb{};
            if (findBomb(playGame, bomb)) {
                playBoard->bombClicked(bomb);
            } else if (findSwap(playGame, ba, bb)) {
                playBoard->swapRequested(ba, bb);
            } else {
                break;
            }
            if (!waitIdle(playGame, *playBoard, 15000))
                break;
            QCoreApplication::processEvents(QEventLoop::AllEvents, 50);
            ++actions;
        }
        std::printf("auto-play level 1: status=%d actions=%d steps=%d score=%d\n",
                    int(playGame.getStatus()), actions, playGame.getStep(), playGame.getScore());
        check(playGame.getStatus() == WIN, "auto-play reaches level 1 win");

        if (playGame.getStatus() == WIN) {
            QElapsedTimer timer;
            timer.start();
            while (timer.elapsed() < 5000 && playGame.getLevelId() == 1) {
                QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
                QThread::msleep(5);
            }
            check(playGame.getLevelId() == 2 && playGame.getStatus() == PLAYING,
                  "auto transition enters level 2");
        }
    }

    std::printf("FAILURES: %d\n", failures);
    return failures == 0 ? 0 : 1;
}
