#pragma once

#include <QWidget>

class Board;

class BoardWidget final : public QWidget
{
public:
    // The caller owns the board and must keep it alive for this widget.
    explicit BoardWidget(const Board& board, QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent*) override;

private:
    QRectF boardRect() const;
    static QRectF cellRect(const QRectF& grid, int row, int col);

    const Board& board_;
};
