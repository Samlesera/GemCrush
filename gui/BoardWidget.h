#pragma once

#include "GameType.h"
#include <QWidget>
#include <QHash>
#include <optional>

class Board;
class QVariantAnimation;

class BoardWidget final : public QWidget
{
    Q_OBJECT
public:
    // The caller owns the board and must keep it alive for this widget.
    explicit BoardWidget(const Board& board, QWidget* parent = nullptr);

signals:
    void swapRequested(Position from, Position to);

protected:
    bool event(QEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void paintEvent(QPaintEvent*) override;

private:
    QRectF boardRect() const;
    static QRectF cellRect(const QRectF& grid, int row, int col);

    using Cell = std::optional<Position>;
    Cell positionAt(QPointF point) const;
    void highlight(Cell& current, Cell next);
    void setHover(Cell next);
    void animateHover(Position cell, bool entering);
    double hoverProgress(Position cell) const;
    void clearHover();
    bool ordinary(Position pos) const;
    void clickCell(Position pos);
    void requestSwap(Position from, Position to);

    const Board& board_;
    Cell hovered_, selected_;
    QHash<int, QVariantAnimation*> transitions_;
    struct Press {
        Position cell;
        QPointF point;
        bool dragged = false;
    };
    std::optional<Press> press_;
};
