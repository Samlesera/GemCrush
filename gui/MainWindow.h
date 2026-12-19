#pragma once

#include "GameType.h"
#include <QWidget>
#include <QPixmap>
#include <array>

class Board;
class BoardWidget;
class Game;
class QAbstractButton;
class ResultOverlay;

class MainWindow final : public QWidget
{
    Q_OBJECT
public:
    using Targets = std::array<int, COLOR_NUM + 1>; // Indexed by GemType.
    explicit MainWindow(const Board& board, QWidget* parent = nullptr);
    BoardWidget* boardWidget() const { return board_; }
    // The caller captures initial targets at level start, before any moves.
    void refreshInfo(const Game& game, const Targets& initial);
    enum class Result { None, Passed, AllClear, Failed, Menu, Help, Paused };
    void showResult(Result result);

signals:
    void pauseRequested();
    void startRequested();
    void resumeRequested();
    void restartRequested();
    void menuRequested();

protected:
    void resizeEvent(QResizeEvent*) override;
    void paintEvent(QPaintEvent*) override;

private:
    BoardWidget* board_;
    QAbstractButton* pause_;
    ResultOverlay* result_;
    QRectF panel_;
    QPixmap sky_;
    Targets initial_{}, remaining_{};
    int level_ = 0, moves_ = 0, score_ = 0;
};
