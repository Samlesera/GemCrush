#include "BoardWidget.h"
#include "Board.h"
#include "GemRenderer.h"
#include "Theme.h"

#include <QPainter>
#include <QPainterPath>

BoardWidget::BoardWidget(const Board& board, QWidget* parent)
    : QWidget(parent), board_(board)
{
}

QRectF BoardWidget::boardRect() const
{
    const QRectF area = contentsRect();
    const double border = 2 * (Theme::margin + Theme::frame + Theme::lip);
    const double side = qMin(area.width() / (COL + border), area.height() / (ROW + border));
    QRectF grid(0, 0, COL * side, ROW * side);
    grid.moveCenter(area.center());
    return grid;
}

QRectF BoardWidget::cellRect(const QRectF& grid, int row, int col)
{
    const double side = grid.width() / COL;
    return {grid.left() + col * side, grid.top() + row * side, side, side};
}

void BoardWidget::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.fillRect(rect(), Theme::background);
    const QRectF grid = boardRect();
    if (grid.isEmpty())
        return;

    const double side = grid.width() / COL;
    const double radius = side * Theme::corner;
    const QRectF base = grid.marginsAdded(QMarginsF(1, 1, 1, 1) * (side * Theme::lip));
    const QRectF frame = base.marginsAdded(QMarginsF(1, 1, 1, 1) * (side * Theme::frame));
    const double outerRadius = radius + grid.left() - frame.left();

    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    p.setBrush(Theme::frameShadow);
    for (int i = 1; i <= Theme::shadowLayers; ++i) {
        const double dy = side * Theme::shadowDepth * i / Theme::shadowLayers;
        const QRectF layer = frame.translated(0, dy).adjusted(-dy/2, -dy/2, dy/2, dy/2);
        p.drawRoundedRect(layer, outerRadius + dy/2, outerRadius + dy/2);
    }

    QLinearGradient gradient(frame.topLeft(), frame.bottomLeft());
    gradient.setColorAt(0, Theme::frameTop);
    gradient.setColorAt(1, Theme::frameBottom);
    p.setBrush(gradient);
    p.drawRoundedRect(frame, outerRadius, outerRadius);
    p.setBrush(Theme::boardBase);
    const double baseRadius = radius + side * Theme::lip;
    p.drawRoundedRect(base, baseRadius, baseRadius);

    QPainterPath mask;
    mask.addRoundedRect(grid, radius, radius);
    p.fillPath(mask, Theme::squares[0]);
    p.setClipPath(mask);
    for (int row = 0; row < ROW; ++row) {
        for (int col = 0; col < COL; ++col) {
            const QRectF cell = cellRect(grid, row, col);
            if ((row + col) % 2)
                p.fillRect(cell, Theme::squares[1]);
        }
    }

    // Fill the union once so crossings have the same opacity as straight lines.
    const double width = qBound(Theme::minGridWidth, side * Theme::gridWidthRatio,
                                Theme::maxGridWidth);
    QPainterPath lines;
    lines.setFillRule(Qt::WindingFill);
    for (int col = 1; col < COL; ++col)
        lines.addRect(grid.left() + col * side - width / 2, grid.top(), width, grid.height());
    for (int row = 1; row < ROW; ++row)
        lines.addRect(grid.left(), grid.top() + row * side - width / 2, grid.width(), width);
    QColor lineColor = Theme::gridLine;
    lineColor.setAlphaF(Theme::gridOpacity);
    p.fillPath(lines, lineColor);

    const double inset = side * Theme::gemInset;
    for (int row = 0; row < ROW; ++row) {
        for (int col = 0; col < COL; ++col) {
            const QRectF cell = cellRect(grid, row, col);
            drawGem(p, cell.adjusted(inset, inset, -inset, -inset), board_.getGem({row, col}));
        }
    }
}
