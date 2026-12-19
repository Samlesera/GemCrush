#include "EliminationRenderer.h"
#include "GemRenderer.h"
#include "Theme.h"
#include <QPainter>

namespace {
// Along-axis coordinates in cells. Both fronts travel at the same speed.
double beamOrigin(const MatchLine& line)
{
    return (line.horizontal ? line.start.col : line.start.row) + line.length * .5;
}

double beamReach(const MatchLine& line)
{
    const double origin = beamOrigin(line);
    return qMax(origin, (line.horizontal ? COL : ROW) - origin);
}
}

double beamArrival(const MatchLine& line, Position cell)
{
    const double center = (line.horizontal ? cell.col : cell.row) + .5;
    return Theme::beamTravelMs * qAbs(center - beamOrigin(line)) / beamReach(line);
}

void drawBeam(QPainter& p, const QRectF& grid, const MatchLine& line, double ms)
{
    using namespace Theme;
    if (ms <= 0 || ms >= beamTravelMs + beamFadeMs)
        return;
    const double side = grid.width() / COL;
    const double origin = beamOrigin(line);
    const double axis = (line.horizontal ? line.start.row : line.start.col) + .5;
    const double reach = beamReach(line) * qMin(1., ms / beamTravelMs);
    const double left = qMax(0., origin - reach);
    const double right = qMin(double(line.horizontal ? COL : ROW), origin + reach);
    p.save();
    p.translate(grid.topLeft());
    p.scale(side, side);
    if (!line.horizontal)
        p.rotate(90);
    p.translate(0, line.horizontal ? axis : -axis);
    p.setOpacity(1 - qMax(0., (ms - beamTravelMs) / beamFadeMs));
    QLinearGradient halo(0, -beamHalo, 0, beamHalo);
    halo.setColorAt(0, Qt::transparent);
    halo.setColorAt(.4, beamGold);
    halo.setColorAt(.5, warmWhite);
    halo.setColorAt(.6, beamGold);
    halo.setColorAt(1, Qt::transparent);
    p.fillRect(QRectF(left, -beamHalo, right-left, 2*beamHalo), halo);
    p.fillRect(QRectF(left, -beamCore/2, right-left, beamCore), Qt::white);
    p.restore();
}

namespace {
using namespace Theme;

double smooth(double t)
{
    return t * t * (3 - 2 * t);
}

// The painter's origin is the cell center. No neighboring board data is used.
void gatherShards(QPainter& p, const QColor& tint, double t)
{
    const double travel = t * t;
    p.save();
    p.setOpacity(qMin(1.0, qMin(t, 1 - t) * 6));
    int index = 0;
    for (const Shard& shard : inward) {
        const int style = index++ % 3;
        p.save();
        p.rotate(shard.angle + (1 - t) * shard.spin * .18);
        p.translate(shard.distance * (1 - travel), 0);
        if (style != 1) {
            QLinearGradient streak(0, 0, trailLength, 0);
            streak.setColorAt(0, paleGold);
            streak.setColorAt(1, Qt::transparent);
            p.setBrush(streak);
            const QPointF tail[] = {{0,-.015}, {trailLength,0}, {0,.015}};
            p.drawConvexPolygon(tail, 3);
        }
        p.rotate(shard.spin * t);
        p.scale(shard.size, shard.size);
        const QPointF facet[] = {{-1,0}, {.15,-.63}, {1,.14}, {-.24,.55}};
        p.setBrush(style == 0 ? paleGold : tint);
        p.drawConvexPolygon(facet, 4);
        p.setBrush(warmWhite);
        p.drawConvexPolygon(facet, 3);
        p.restore();
    }
    p.restore();
}
}

void drawBombCreation(QPainter& p, const QRectF& cell, GemType original, double ms)
{
    using namespace Theme;
    const auto phase = [ms](int a, int b) { return qBound(0., (ms - a) / (b - a), 1.); };
    const auto artwork = [&cell](double scale) {
        const double pad = cell.width() * (.5 - (.5 - gemInset) * scale);
        return cell.adjusted(pad, pad, -pad, -pad);
    };
    const double activation = smooth(phase(0, activateMs));
    const double gather = phase(activateMs, gatherMs);
    const double core = smooth(phase(coreStartMs, corePeakMs));
    const double reveal = phase(revealMs, overshootMs);
    const QColor& tint = original == RED ? ruby.primary : original == BLUE ? sapphire.primary
                       : original == GREEN ? emerald.primary : amber.primary;
    p.save();
    if (ms < gatherMs) {
        p.setOpacity(1 - smooth(gather));
        drawGem(p, artwork((1 - (1 - tightenScale) * activation) * (1 - gather * gather)), original);
    }

    p.save();
    p.translate(cell.center());
    p.scale(cell.width(), cell.width());
    p.setPen(Qt::NoPen);
    if (gather > 0 && gather < 1)
        gatherShards(p, tint, gather);

    const double light = activation * (1 - smooth(phase(corePeakMs, recoilMs)));
    if (light > 0) {
        const double radius = haloRadius * (.52 + .48 * core);
        QRadialGradient glow(0, 0, radius);
        glow.setColorAt(0, warmWhite);
        glow.setColorAt(.22, paleGold);
        glow.setColorAt(.55, QColor(255, 188, 72, 110));
        glow.setColorAt(1, Qt::transparent);
        p.setOpacity(light);
        p.setBrush(glow);
        p.drawEllipse(QPointF(), radius, radius);
        p.setBrush(warmWhite);
        const double dot = .035 + .095 * core;
        p.drawEllipse(QPointF(), dot, dot);
        if (ms > activateMs && ms < corePeakMs) {
            const double r = arcRadius * (1 - core) + .045;
            p.setOpacity(gather * (1 - core));
            p.setPen(QPen(paleGold, .018, Qt::SolidLine, Qt::RoundCap));
            p.setBrush(Qt::NoBrush);
            p.rotate(120 * gather);
            for (int i = 0; i < 3; ++i) {
                p.drawArc(QRectF(-r, -r, 2*r, 2*r), 0, 62 * 16);
                p.rotate(120);
            }
        }
    }
    p.restore();

    if (ms > revealMs) {
        const double growth = 1 - (1 - reveal) * (1 - reveal);
        const double scale = seedScale + (bombPeak - seedScale) * growth
                           + (recoilScale - bombPeak) * smooth(phase(overshootMs, recoilMs))
                           + (1 - recoilScale) * smooth(phase(recoilMs, creationMs));
        p.setOpacity(smooth(reveal));
        drawGem(p, artwork(scale), BOMB);
    }
    p.restore();
}
