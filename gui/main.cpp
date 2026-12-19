#include "GameController.h"
#include "Game.h"
#include "MainWindow.h"

#include <QApplication>
#include <cstdlib>
#include <ctime>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    // 声明顺序保证：controller 先析构，随后窗口，最后棋盘；窗口销毁前棋盘一直有效。
    Game game{Level{}};
    MainWindow window(game.getBoard());
    GameController controller(game, window);

    window.show();
    return app.exec();
}
