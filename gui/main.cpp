#include "BoardWidget.h"
#include "Board.h"
#include "Theme.h"

#include <QApplication>
#include <QMainWindow>
#include <cstdlib>
#include <ctime>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    Board board;
    board.initBoard();

    QMainWindow window;
    window.setWindowTitle(QStringLiteral("GemCrush"));
    window.setCentralWidget(new BoardWidget(board, &window));
    window.setMinimumSize(Theme::minimumWindow);
    window.resize(Theme::initialWindow);
    window.show();
    return app.exec();
}
