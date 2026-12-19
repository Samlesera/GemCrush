#include "GemRenderer.h"
#include "Theme.h"

#include <QPainter>
#include <QPainterPath>
#include <cmath>

namespace {
using namespace Theme;

// All artwork uses a 100-unit square with light from the upper left.
void jewel(QPainter& p, const Palette& c, GemType type)
{
    p.translate(50, 50);
    p.scale(gemSize, gemSize);
    const bool round = type == BLUE;
    const int n = round ? 16 : type == RED ? 4 : type == YELLOW ? 6 : 8;
    const double step = 2 * std::acos(-1.0) / n;
    const double offset = type == GREEN ? step / 2 : 0;
    QPolygonF outer, inner;
    for (int i = 0; i < n; ++i) {
        const double a = i * step + offset;
        const QPointF v(std::sin(a), -std::cos(a));
        outer << v * (50 / std::cos(offset));
        inner << v * 29 + QPointF(-3, -5);
    }
    QPainterPath shape;
    if (round)
        shape.addEllipse(QPointF(), 50, 50);
    else
        shape.addPolygon(outer);
    p.fillPath(shape.translated(0, 2), shadow);
    p.fillPath(shape, c.deep);
    p.setClipPath(shape, Qt::IntersectClip);

    for (int i = 0; i < n; ++i) {
        const int j = (i + 1) % n;
        const QPointF a = outer[i] * (round ? 1.025 : 1.0);
        const QPointF b = outer[j] * (round ? 1.025 : 1.0);
        const QPointF mid = (a + b) / 2;
        const double light = -mid.x() - mid.y();
        const QColor edge = light > 30 ? c.light : light > -20 ? c.primary : c.shade;
        QLinearGradient cut(mid, inner[i]);
        cut.setColorAt(0, edge);
        cut.setColorAt(1, light > 0 ? c.primary : c.deep);
        p.setBrush(cut);
        p.drawPolygon(QPolygonF{a, b, inner[j], inner[i]});
        p.setBrush(light > 0 ? sheen : shadow);
        p.drawPolygon(QPolygonF{a, inner[j], inner[i]});
    }
    QLinearGradient top(-14, -32, 9, 24);
    top.setColorAt(0, c.light);
    top.setColorAt(0.52, c.primary);
    top.setColorAt(1, c.shade);
    p.setBrush(top);
    p.setPen(QPen(sheen, 1.4));
    p.drawPolygon(inner);
    p.setPen(Qt::NoPen);
    p.setBrush(shine);
    p.drawPolygon(QPolygonF{inner.last(), inner[0], inner[0] * .76, inner.last() * .85});
}

void bomb(QPainter& p)
{
    p.setBrush(Qt::NoBrush);
    QPainterPath fuse;
    fuse.moveTo(59, 26);
    fuse.cubicTo(61, -3, 79, 31, 83, 14);
    p.setPen(QPen(rope, 7, Qt::SolidLine, Qt::RoundCap));
    p.drawPath(fuse);
    p.setPen(QPen(cord, 3, Qt::SolidLine, Qt::RoundCap));
    p.drawPath(fuse.translated(0, -1));
    p.setPen(Qt::NoPen);
    p.setBrush(fire);
    p.drawPolygon(QPolygonF{{83,0},{87,9},{98,6},{91,15},{99,22},{87,20},
                             {83,30},{79,20},{69,22},{75,14},{69,5},{79,9}});
    p.setBrush(spark);
    p.drawEllipse(QPointF(83,14), 7, 7);
    p.save();
    p.translate(58, 25);
    p.rotate(19);
    QLinearGradient metal(-13, 0, 13, 0);
    metal.setColorAt(0, graphite);
    metal.setColorAt(.3, steel);
    metal.setColorAt(1, black);
    p.setBrush(metal);
    p.drawRoundedRect(QRectF(-13,-6,26,17), 4, 4);
    p.restore();

    QRadialGradient body(30, 39, 57);
    body.setColorAt(0, steel);
    body.setColorAt(.38, graphite);
    body.setColorAt(.83, black);
    body.setColorAt(1, graphite);
    p.setBrush(body);
    p.drawEllipse(QPointF(46,59), 39, 39);
    p.setPen(QPen(shine, 5, Qt::SolidLine, Qt::RoundCap));
    p.drawArc(QRectF(16,29,60,60), 110*16, 38*16);
    p.setPen(QPen(sheen, 2, Qt::SolidLine, Qt::RoundCap));
    p.drawArc(QRectF(12,25,68,68), -72*16, 49*16);
}
}

void drawGem(QPainter& painter, const QRectF& rect, GemType type)
{
    if (type == EMPTY || rect.isEmpty())
        return;

    const double size = qMin(rect.width(), rect.height()) * (type == BOMB ? 1 - 2 * Theme::bombPadding : 1);
    painter.save();
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::NoPen);
    painter.translate(rect.center() - QPointF(size / 2, size / 2));
    painter.scale(size / 100, size / 100);
    if (type == BOMB) {
        bomb(painter);
    } else {
        const auto& colors = type == RED ? Theme::ruby : type == YELLOW ? Theme::amber
                           : type == BLUE ? Theme::sapphire : Theme::emerald;
        jewel(painter, colors, type);
    }
    painter.restore();
}
