#include "BoardWidget.h"
#include "SoundManager.h"
#include "Board.h"
#include "GemRenderer.h"
#include "Match.h"
#include "EliminationRenderer.h"
#include "Theme.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QSequentialAnimationGroup>
#include <QVariantAnimation>
#include <cmath>

namespace {
bool sameCell(Position a, Position b)
{
    return a.row == b.row && a.col == b.col;
}
}

BoardWidget::BoardWidget(const Board& board, QWidget* parent)
    : QWidget(parent), sounds_(new SoundManager(this)),
      timeline_(new QSequentialAnimationGroup(this)), board_(board)
{
    setMouseTracking(true);
    auto colors = palette();
    colors.setColor(QPalette::Window, Theme::background);
    setPalette(colors);
    setAutoFillBackground(true);
    setFocusPolicy(Qt::ClickFocus);
    connect(timeline_, &QSequentialAnimationGroup::finished, this, [this] {
        if (!falls_.isEmpty()) {
            const auto mode = gravityMode_;
            clearFalls();
            restoreHover();
            update();
            if (mode == GravityMode::Combined)
                emit gravityAnimationFinished();
            else if (mode == GravityMode::Filling)
                emit fillingAnimationFinished();
            else
                emit fallingAnimationFinished();
            return;
        }
        if (eliminating()) {
            clearElimination();
            restoreHover();
            update();
            emit eliminationAnimationFinished();
            return;
        }
        if (motion_->mode == SwapMode::Forward) {
            motion_->holding = true;
            update();
        } else {
            resetSwap();
        }
        emit swapAnimationFinished();
    });
}

bool BoardWidget::playSwap(Position from, Position to, GemType first, GemType second, SwapMode mode)
{
    if (paused_ || animationBusy() || !board_.isAdjacent(from, to))
        return false;

    clearInteraction();
    motion_ = Motion{from, to, first, second, mode, mode == SwapMode::Reverse ? 1.0 : 0.0};
    timeline_->clear();
    auto addLeg = [this](double start, double end, int duration) {
        auto* leg = new QVariantAnimation;
        leg->setStartValue(start);
        leg->setEndValue(end);
        leg->setDuration(duration);
        leg->setEasingCurve(Theme::swapEasing);
        connect(leg, &QVariantAnimation::valueChanged, this, [this](const QVariant& value) {
            motion_->progress = value.toDouble();
            update();
        });
        timeline_->addAnimation(leg);
    };
    if (mode != SwapMode::Reverse)
        addLeg(0, 1, Theme::swapForwardMs);
    if (mode == SwapMode::RoundTrip)
        timeline_->addPause(Theme::swapPauseMs);
    if (mode != SwapMode::Forward)
        addLeg(1, 0, Theme::swapReturnMs);
    timeline_->start();
    return true;
}

void BoardWidget::resetSwap()
{
    motion_.reset();
    restoreHover();
    update();
}

bool BoardWidget::playElimination(const Board& before, const Board& after)
{
    if (paused_ || animationBusy())
        return false;

    QHash<int, GemType> changes, creations;
    QSet<int> blasts;
    for (int row = 0; row < ROW; ++row) {
        for (int col = 0; col < COL; ++col) {
            const Position pos{row, col};
            const GemType oldGem = before.getGem(pos);
            const GemType newGem = after.getGem(pos);
            if (oldGem == newGem)
                continue;
            if (oldGem == BOMB && newGem == EMPTY) {
                blasts.insert(row * COL + col);
                continue;
            }
            if (oldGem < RED || oldGem > GREEN || (newGem != EMPTY && newGem != BOMB)) {
                qWarning("Unsupported elimination at (%d,%d): %d -> %d", row, col, oldGem, newGem);
                return false;
            }
            auto& batch = newGem == BOMB ? creations : changes;
            batch.insert(row * COL + col, oldGem);
        }
    }
    if (changes.isEmpty() && creations.isEmpty() && blasts.isEmpty())
        return false;

    clearInteraction();
    for (GemType type : std::as_const(changes)) {
        if (!fragments_.contains(type))
            fragments_.insert(type, splitGem(type));
    }
    disappearing_.swap(changes);
    formingBombs_.swap(creations);
    blasts_.swap(blasts);
    prepareBeams(before);
    double last = 0;
    for (double delay : std::as_const(shatterDelays_))
        last = qMax(last, delay);
    int end = Theme::eliminationMs + qCeil(last);
    if (!blasts_.isEmpty())
        end = qMax(end, Theme::blastMs);
    startBatch(formingBombs_.isEmpty() ? end : qMax(end, Theme::creationMs));
    sounds_->play(!blasts_.isEmpty() ? SoundManager::Explode :
                  !formingBombs_.isEmpty() ? SoundManager::Create :
                  !beams_.isEmpty() ? SoundManager::Beam : SoundManager::Match);
    return true;
}

void BoardWidget::prepareBeams(const Board& before)
{
    // A direct bomb click starts on a settled board with no matches.
    Match match;
    SqList lines;
    if (!match.findMatch(before, lines))
        return;

    // Only annotate a fully explained snapshot. Never add cells to the removal set.
    QList<MatchLine> beams;
    QSet<int> covered, intersections;
    QHash<int, double> delays;
    for (int i = 0; i < lines.getLength(); ++i) {
        MatchLine line;
        if (!lines.get(i, line))
            return;
        for (int j = 0; j < i; ++j) {
            MatchLine other;
            Position cross;
            if (lines.get(j, other) && match.checkSpecial(line, other, cross))
                intersections.insert(cross.row * COL + cross.col);
        }
        const bool full = line.length >= 4;
        if (full)
            beams.append(line);
        const int first = full ? 0 : (line.horizontal ? line.start.col : line.start.row);
        const int limit = full ? (line.horizontal ? COL : ROW) : first + line.length;
        for (int k = first; k < limit; ++k) {
            const Position pos = line.horizontal ? Position{line.start.row, k} : Position{k, line.start.col};
            const int index = pos.row * COL + pos.col;
            if (before.getGem(pos) == EMPTY)
                continue;
            if (!disappearing_.contains(index) && !formingBombs_.contains(index) && !blasts_.contains(index))
                return;
            covered.insert(index);
            if (full && disappearing_.contains(index)) {
                const double arrival = beamArrival(line, pos);
                delays.insert(index, qMin(arrival, delays.value(index, arrival)));
            }
        }
    }
    // Blast collateral can extend beyond a confirmed line. Require a bomb on
    // the matched footprint before allowing any extra removals.
    const bool mixed = covered.intersects(blasts_);
    if (beams.isEmpty() || (!mixed && (!blasts_.isEmpty()
        || covered.size() != disappearing_.size() + formingBombs_.size()))
        || intersections.size() != formingBombs_.size())
        return;
    for (int index : intersections)
        if (!formingBombs_.contains(index))
            return;
    beams_.swap(beams);
    shatterDelays_.swap(delays);
}

void BoardWidget::startBatch(int durationMs)
{
    timeline_->clear();
    auto* batch = new QVariantAnimation;
    batch->setDuration(durationMs);
    batch->setStartValue(0.0);
    batch->setEndValue(double(durationMs));
    connect(batch, &QVariantAnimation::valueChanged, this, [this] { update(); });
    timeline_->addAnimation(batch);
    timeline_->start();
}

QList<BoardWidget::Fragment> BoardWidget::splitGem(GemType type)
{
    using namespace Theme;
    constexpr int size = crystalPixels;
    QImage source(size, size, QImage::Format_ARGB32_Premultiplied);
    source.fill(Qt::transparent);
    QPainter painter(&source);
    drawGem(painter, source.rect(), type);
    painter.end();

    // Assign each source pixel to exactly one nearest seed. Cache the partition
    // across colors, then crop each piece around its visible pixels.
    static const auto regions = [] {
        QVector<int> labels(size * size);
        for (int y = 0; y < size; ++y) {
            for (int x = 0; x < size; ++x) {
                double best = 2;
                for (int i = 0; i < int(std::size(cuts)); ++i) {
                    const double dx = (x + 0.5) / size - 0.5 - cuts[i].x;
                    const double dy = (y + 0.5) / size - 0.5 - cuts[i].y;
                    const double distance = dx * dx + dy * dy;
                    if (distance < best) {
                        best = distance;
                        labels[y * size + x] = i;
                    }
                }
            }
        }
        return labels;
    }();

    QList<Fragment> pieces;
    for (int i = 0; i < int(std::size(cuts)); ++i) {
        QImage layer(size, size, source.format());
        layer.fill(Qt::transparent);
        QRect bounds;
        for (int y = 1; y < size - 1; ++y) {
            const auto* src = reinterpret_cast<const QRgb*>(source.constScanLine(y));
            auto* dst = reinterpret_cast<QRgb*>(layer.scanLine(y));
            for (int x = 1; x < size - 1; ++x) {
                const int k = y * size + x;
                if (regions[k] != i || !qAlpha(src[x]))
                    continue;
                bounds |= QRect(x, y, 1, 1);
                const bool lit = regions[k-1] != i || regions[k-size] != i;
                const bool dark = regions[k+1] != i || regions[k+size] != i;
                const auto edge = [&](int channel) {
                    if (lit)
                        return qRound(channel + (qAlpha(src[x]) - channel) * edgeLight);
                    return dark ? qRound(channel * edgeShade) : channel;
                };
                dst[x] = qRgba(edge(qRed(src[x])), edge(qGreen(src[x])),
                               edge(qBlue(src[x])), qAlpha(src[x]));
            }
        }
        if (bounds.isEmpty())
            continue;
        const auto& cut = cuts[i];
        const QPointF direction(cut.x, cut.y);
        pieces.append(Fragment{layer.copy(bounds), QRectF(bounds).center() / size - QPointF(.5, .5),
                               direction * (cut.travel / QLineF({}, direction).length()), cut.spin});
    }
    return pieces;
}

void BoardWidget::clearElimination()
{
    blasts_.clear();
    beams_.clear();
    shatterDelays_.clear();
    disappearing_.clear();
    formingBombs_.clear();
    fragments_.clear();
}

void BoardWidget::drawShattering(QPainter& p, const QRectF& grid, double elapsed) const
{
    using namespace Theme;
    const auto phase = [](double ms, int start, int end) {
        return qBound(0.0, (ms - start) / (end - start), 1.0);
    };
    const QEasingCurve charging(chargeCurve), scattering(scatterCurve);
    const double side = grid.width() / COL;
    p.save();
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    for (auto it = disappearing_.cbegin(); it != disappearing_.cend(); ++it) {
        const double ms = elapsed - shatterDelays_.value(it.key());
        if (ms >= eliminationMs)
            continue;
        const double charge = charging.valueForProgress(phase(ms, 0, chargeMs));
        const double width = side * (1 - 2 * gemInset) * (1 + (peakScale - 1) * charge);
        const QRectF cell = cellRect(grid, it.key() / COL, it.key() % COL);
        const QPointF center = cell.center();
        if (ms <= chargeMs) {
            const double pad = (side - width) / 2;
            drawGem(p, cell.adjusted(pad, pad, -pad, -pad), it.value());
            continue;
        }
        const double fracture = phase(ms, chargeMs, fractureMs);
        const double flight = phase(ms, fractureMs, eliminationMs);
        const double spread = scattering.valueForProgress(flight);
        const double fade = phase(ms, fadeMs, eliminationMs);
        const double remaining = 1 - fade * fade;
        const auto& pieces = fragments_.constFind(it.value()).value();
        const double angle = (it.key() % 5 - 2) * spinVariation;
        for (const Fragment& part : pieces) {
            const QPointF drift = QTransform().rotate(angle).map(part.travel);
            const QPointF offset = drift * (crackGap * fracture + spread)
                                 + QPointF(0, gravity * flight * flight);
            p.save();
            p.translate(center + part.origin * width + offset * side);
            p.rotate(part.spin * flight + angle * flight);
            const double scale = width / crystalPixels * remaining;
            p.scale(scale, scale);
            p.setOpacity(remaining);
            p.drawImage(-QPointF(part.image.width(), part.image.height()) / 2, part.image);
            p.restore();
        }
    }

    p.setPen(Qt::NoPen);
    for (auto it = disappearing_.cbegin(); it != disappearing_.cend(); ++it) {
        const double ms = elapsed - shatterDelays_.value(it.key());
        if (ms <= 0 || ms >= sparkEndMs)
            continue;
        const QRectF cell = cellRect(grid, it.key() / COL, it.key() % COL);
        const QPointF center = cell.center();
        if (ms < fractureMs) {
            const double charge = charging.valueForProgress(phase(ms, 0, chargeMs));
            const double fracture = phase(ms, chargeMs, fractureMs);
            QRadialGradient glint(center, side * glintRadius);
            glint.setColorAt(0, shine);
            glint.setColorAt(1, Qt::transparent);
            p.setOpacity(glintOpacity * charge * (1 - fracture));
            p.fillRect(cell, glint);
        } else if (ms < sparkEndMs) {
            const double t = phase(ms, fractureMs, sparkEndMs);
            p.save();
            p.translate(center);
            p.setOpacity(1 - t);
            p.setBrush(shine);
            const double r = side * sparkSize * (1 - t);
            const double d = side * sparkReach * (1 - (1-t)*(1-t));
            for (int i = 0; i < sparks; ++i) {
                p.rotate(360.0 / sparks);
                p.drawPolygon(QPolygonF{{d-r,0},{d,r/3},{d+r,0},{d,-r/3}});
            }
            p.restore();
        }
    }
    p.restore();
}

bool BoardWidget::playFalling(const Board& before, const Board& after)
{
    QList<Fall> moves;
    if (paused_ || animationBusy() || !appendFalls(before, after, moves))
        return false;
    return startGravity(std::move(moves), GravityMode::Falling);
}

bool BoardWidget::playGravity(const Board& beforeFall, const Board& afterFall, const Board& afterFill)
{
    QList<Fall> moves;
    if (paused_ || animationBusy() || !appendFalls(beforeFall, afterFall, moves)
        || !appendEntries(afterFall, afterFill, moves))
        return false;
    return startGravity(std::move(moves), GravityMode::Combined);
}

bool BoardWidget::appendFalls(const Board& before, const Board& after, QList<Fall>& moves)
{
    const auto matches = [&after](Position pos, GemType expected) {
        const GemType actual = after.getGem(pos);
        if (actual == expected)
            return true;
        qWarning("Invalid falling snapshot at (%d,%d): expected %d, got %d",
                 pos.row, pos.col, expected, actual);
        return false;
    };
    for (int col = 0; col < COL; ++col) {
        int gaps = 0;
        for (int row = ROW - 1; row >= 0; --row) {
            const Position from{row, col};
            const GemType type = before.getGem(from);
            if (type == EMPTY) {
                ++gaps;
                continue;
            }
            // Column order identifies each gem even when adjacent colors coincide.
            const Position to{row + gaps, col};
            if (!matches(to, type))
                return false;
            if (gaps > 0)
                moves.append(Fall{from, to, type, gaps, 0});
        }
        for (int row = 0; row < gaps; ++row) {
            if (!matches({row, col}, EMPTY))
                return false;
        }
    }
    return true;
}

bool BoardWidget::startGravity(QList<Fall> moves, GravityMode mode)
{
    if (moves.isEmpty())
        return false;

    clearInteraction();
    gravityMode_ = mode;
    falls_.swap(moves);
    double longest = 0;
    for (Fall& fall : falls_) {
        fall.durationMs = Theme::fallUnitMs * std::sqrt(fall.distance);
        longest = qMax(longest, fall.durationMs);
        if (fall.from.row >= 0)
            fallCells_.insert(fall.from.row * COL + fall.from.col);
        fallCells_.insert(fall.to.row * COL + fall.to.col);
    }
    startBatch(qCeil(longest) + Theme::landingMs);
    return true;
}

void BoardWidget::clearFalls()
{
    falls_.clear();
    fallCells_.clear();
}

void BoardWidget::drawFalls(QPainter& p, const QRectF& grid) const
{
    const auto* batch = static_cast<QVariantAnimation*>(timeline_->animationAt(0));
    const double elapsed = batch->currentValue().toDouble();
    const double side = grid.width() / COL;
    const double inset = side * Theme::gemInset;
    for (const Fall& fall : falls_) {
        const double t = qMin(1.0, elapsed / fall.durationMs);
        QRectF cell = cellRect(grid, fall.from.row, fall.from.col);
        cell.translate(0, side * fall.distance * t * t);
        const QRectF art = cell.adjusted(inset, inset, -inset, -inset);
        const double landing = (elapsed - fall.durationMs) / Theme::landingMs;
        p.save();
        if (landing > 0 && landing < 1) {
            const double pulse = 4 * landing * (1 - landing);
            const QPointF anchor(art.center().x(), art.bottom());
            p.translate(anchor);
            p.scale(1 + Theme::landingStretch * pulse, 1 - Theme::landingSquash * pulse);
            p.translate(-anchor);
        }
        drawGem(p, art, fall.type);
        p.restore();
    }
}

bool BoardWidget::playFilling(const Board& before, const Board& after)
{
    QList<Fall> moves;
    if (paused_ || animationBusy() || !appendEntries(before, after, moves))
        return false;
    return startGravity(std::move(moves), GravityMode::Filling);
}

bool BoardWidget::appendEntries(const Board& before, const Board& after, QList<Fall>& entries)
{
    for (int col = 0; col < COL; ++col) {
        int gaps = 0;
        while (gaps < ROW && before.getGem({gaps, col}) == EMPTY)
            ++gaps;

        for (int row = 0; row < ROW; ++row) {
            const Position target{row, col};
            const GemType old = before.getGem(target);
            const GemType gem = after.getGem(target);
            if (row < gaps && gem >= RED && gem <= GREEN) {
                // Negative rows are visual coordinates used only by cellRect().
                entries.append(Fall{{row - gaps, col}, target, gem, gaps, 0});
            } else if (old == EMPTY || old != gem) {
                qWarning("Invalid filling at (%d,%d): %d -> %d, top gaps: %d",
                         row, col, old, gem, gaps);
                return false;
            }
        }
    }
    return true;
}

bool BoardWidget::animationBusy() const
{
    return swapBusy() || eliminating() || !falls_.isEmpty();
}

void BoardWidget::clearInteraction()
{
    press_.reset();
    selected_.reset();
    clearHover();
}

void BoardWidget::restoreHover()
{
    if (acceptsInput() && isVisible() && isActiveWindow() && underMouse())
        setHover(positionAt(mapFromGlobal(QCursor::pos())));
}

void BoardWidget::setInputMode(InputMode mode)
{
    if (inputMode_ == mode)
        return;
    inputMode_ = mode;
    clearInteraction();
    restoreHover();
}

bool BoardWidget::allowsGem(GemType type) const
{
    return type != EMPTY && (inputMode_ == InputMode::Normal
        || (inputMode_ == InputMode::BombOnly && type == BOMB));
}

void BoardWidget::setInputEnabled(bool enabled)
{
    if (inputEnabled_ == enabled)
        return;
    inputEnabled_ = enabled;
    if (enabled)
        restoreHover();
    else
        clearInteraction();
}

void BoardWidget::cancelAllAnimations()
{
    sounds_->stop();
    timeline_->stop();
    motion_.reset();
    clearElimination();
    clearFalls();
    clearInteraction();
}

void BoardWidget::cancelSwap()
{
    if (motion_) {
        timeline_->stop();
        resetSwap();
    }
}

void BoardWidget::releaseSwapFrame()
{
    if (motion_ && motion_->holding)
        resetSwap();
}

void BoardWidget::drawSwap(QPainter& painter, const QRectF& grid) const
{
    const auto& m = *motion_;
    const QRectF a = cellRect(grid, m.from.row, m.from.col);
    const QRectF b = cellRect(grid, m.to.row, m.to.col);
    const double t = m.progress;
    const double side = a.width();
    const double arc = 4 * t * (1 - t) * side * Theme::swapArc;
    const QPointF bend = m.from.row == m.to.row ? QPointF(0, -arc) : QPointF(-arc, 0);
    const QPointF shift = (b.center() - a.center()) * t + bend;
    const double pad = side * Theme::gemInset;
    // Keep the originating gem in front throughout both legs.
    drawGem(painter, b.adjusted(pad, pad, -pad, -pad).translated(-shift), m.second);
    drawGem(painter, a.adjusted(pad, pad, -pad, -pad).translated(shift), m.first);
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

BoardWidget::Cell BoardWidget::positionAt(QPointF point) const
{
    const QRectF grid = boardRect();
    if (grid.isEmpty() || point.x() < grid.left() || point.x() >= grid.right()
        || point.y() < grid.top() || point.y() >= grid.bottom())
        return std::nullopt;

    const double side = grid.width() / COL;
    Position pos{int((point.y() - grid.top()) / side),
                 int((point.x() - grid.left()) / side)};
    if (!board_.isValidPosition(pos))
        return std::nullopt;
    return pos;
}

void BoardWidget::highlight(Cell& current, Cell next)
{
    if ((!current && !next) || (current && next && sameCell(*current, *next)))
        return;
    for (const Cell& cell : {current, next}) {
        if (cell)
            update(cellRect(boardRect(), cell->row, cell->col).toAlignedRect());
    }
    current = next;
}

double BoardWidget::hoverProgress(Position cell) const
{
    if (auto* animation = transitions_.value(cell.row * COL + cell.col))
        return animation->currentValue().toDouble();
    return hovered_ && sameCell(*hovered_, cell) ? 1.0 : 0.0;
}

void BoardWidget::animateHover(Position cell, bool entering)
{
    const int key = cell.row * COL + cell.col;
    const double start = hoverProgress(cell);
    const double end = entering ? 1.0 : 0.0;
    auto* animation = transitions_.take(key);
    if (animation)
        animation->stop();
    if (start == end) {
        if (animation)
            animation->deleteLater();
        return;
    }

    if (!animation) {
        animation = new QVariantAnimation(this);
        connect(animation, &QVariantAnimation::valueChanged, this, [this, cell] {
            update(cellRect(boardRect(), cell.row, cell.col).toAlignedRect());
        });
        connect(animation, &QVariantAnimation::finished, this, [this, key, animation] {
            transitions_.remove(key);
            animation->deleteLater();
        });
    }
    transitions_.insert(key, animation);
    animation->setStartValue(start);
    animation->setEndValue(end);
    animation->setDuration(entering ? Theme::hoverInMs : Theme::hoverOutMs);
    animation->setEasingCurve(Theme::hoverEasing);
    animation->start();
}

void BoardWidget::setHover(Cell next)
{
    if (next && !allowsGem(board_.getGem(*next)))
        next.reset();
    if (hovered_ && next && sameCell(*hovered_, *next))
        return;
    // Sample both transitions before changing the steady-state hover target.
    if (hovered_)
        animateHover(*hovered_, false);
    if (next)
        animateHover(*next, true);
    highlight(hovered_, next);
}

void BoardWidget::clearHover()
{
    for (auto* animation : transitions_) {
        animation->stop();
        animation->deleteLater();
    }
    transitions_.clear();
    hovered_.reset();
    update();
}

bool BoardWidget::ordinary(Position pos) const
{
    const GemType type = board_.getGem(pos);
    return type != EMPTY && type != BOMB;
}

void BoardWidget::requestSwap(Position from, Position to)
{
    highlight(selected_, {});
    if (board_.isValidPosition(to) && board_.isAdjacent(from, to)
        && ordinary(from) && ordinary(to))
        emit swapRequested(from, to);
}

void BoardWidget::clickCell(Position pos)
{
    if (!ordinary(pos) || (selected_ && sameCell(*selected_, pos)))
        highlight(selected_, {});
    else if (selected_ && board_.isAdjacent(*selected_, pos))
        requestSwap(*selected_, pos);
    else
        highlight(selected_, pos);
}

void BoardWidget::pauseAnimations()
{
    manualPause_ = true;
    syncPause();
}

void BoardWidget::resumeAnimations()
{
    manualPause_ = false;
    syncPause();
}

void BoardWidget::syncPause()
{
    const bool pause = manualPause_ || hidden_ || window()->isMinimized();
    if (paused_ == pause)
        return;
    paused_ = pause;
    if (paused_) {
        sounds_->stop();
        clearInteraction();
        if (timeline_->state() == QAbstractAnimation::Running)
            timeline_->pause();
    } else {
        // A held Forward frame or a cancelled animation has a stopped timeline.
        if (timeline_->state() == QAbstractAnimation::Paused)
            timeline_->resume();
        restoreHover();
        update();
    }
    emit animationsPausedChanged(paused_);
}

bool BoardWidget::eventFilter(QObject* watched, QEvent* e)
{
    if (watched == observedWindow_ && e->type() == QEvent::WindowStateChange)
        syncPause();
    return false;
}

bool BoardWidget::event(QEvent* e)
{
    if (!acceptsInput() && (e->type() == QEvent::MouseButtonPress
                       || e->type() == QEvent::MouseButtonDblClick
                       || e->type() == QEvent::MouseMove
                       || e->type() == QEvent::MouseButtonRelease))
        return true;
    switch (e->type()) {
    case QEvent::EnabledChange:
        if (!isEnabled())
            clearInteraction();
        break;
    case QEvent::Hide:
        hidden_ = true;
        syncPause();
        break;
    case QEvent::Show:
    case QEvent::ParentChange: {
        // Show also covers reparenting an ancestor while this child was hidden.
        QWidget* top = window();
        if (observedWindow_ != top) {
            if (observedWindow_)
                observedWindow_->removeEventFilter(this);
            observedWindow_ = top == this ? nullptr : top;
            if (observedWindow_)
                observedWindow_->installEventFilter(this);
        }
        if (e->type() == QEvent::Show)
            hidden_ = false;
        syncPause();
        break;
    }
    case QEvent::WindowStateChange:
        syncPause();
        break;
    case QEvent::WindowDeactivate:
    case QEvent::FocusOut:
    case QEvent::UngrabMouse:
        clearInteraction();
        break;
    case QEvent::Leave:
    case QEvent::Resize:
        press_.reset();
        setHover({});
        break;
    default:
        break;
    }
    return QWidget::event(e);
}

void BoardWidget::mousePressEvent(QMouseEvent* e)
{
    if (e->button() != Qt::LeftButton)
        return;
    const Cell cell = positionAt(e->position());
    setHover(cell);
    press_.reset();
    const GemType type = cell ? board_.getGem(*cell) : EMPTY;
    if (allowsGem(type))
        press_ = Press{*cell, e->position(), type};
    if (type == EMPTY || type == BOMB)
        highlight(selected_, {});
}

void BoardWidget::mouseMoveEvent(QMouseEvent* e)
{
    const Cell cell = positionAt(e->position());
    setHover(cell);
    if (!press_)
        return;
    if (!cell || !(e->buttons() & Qt::LeftButton)) {
        press_.reset();
        highlight(selected_, {});
        return;
    }
    const QPointF delta = e->position() - press_->point;
    if (qMax(qAbs(delta.x()), qAbs(delta.y())) >= boardRect().width() / COL * Theme::dragThreshold)
        press_->dragged = true;
}

void BoardWidget::mouseReleaseEvent(QMouseEvent* e)
{
    if (e->button() != Qt::LeftButton || !press_)
        return;
    const Press start = *press_;
    press_.reset();
    const Cell end = positionAt(e->position());
    setHover(end);
    if (!end || board_.getGem(start.cell) != start.type) {
        highlight(selected_, {});
        return;
    }

    const QPointF delta = e->position() - start.point;
    const double dx = qAbs(delta.x()), dy = qAbs(delta.y());
    const double threshold = boardRect().width() / COL * Theme::dragThreshold;
    if (qMax(dx, dy) < threshold) {
        if (start.dragged || !sameCell(start.cell, *end))
            return;
        if (start.type == BOMB)
            emit bombClicked(start.cell);
        else
            clickCell(start.cell);
        return;
    }
    if (start.type == BOMB)
        return;

    Position to = start.cell;
    if (dx > dy)
        to.col += delta.x() > 0 ? 1 : -1;
    else if (dy > dx)
        to.row += delta.y() > 0 ? 1 : -1;
    else {
        highlight(selected_, {});
        return;
    }
    requestSwap(start.cell, to);
}

void BoardWidget::paintEvent(QPaintEvent*)
{
    QPainter p(this);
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
    using namespace Theme::Window;
    gradient.setColorAt(0, bevel);
    gradient.setColorAt(.05, steel);
    gradient.setColorAt(.45, metal);
    gradient.setColorAt(.91, steel);
    gradient.setColorAt(1, metal);
    p.setPen(QPen(ice, side * .019));
    p.setBrush(gradient);
    p.drawRoundedRect(frame, outerRadius, outerRadius);
    p.setBrush(Qt::NoBrush);
    const double seam = side * .055;
    p.setPen(QPen(metal, side * .026));
    p.drawRoundedRect(frame.adjusted(seam,seam,-seam,-seam), outerRadius-seam, outerRadius-seam);
    p.setPen(QPen(bevel, side * .012));
    p.setBrush(Theme::boardBase);
    const double baseRadius = radius + side * Theme::lip;
    p.drawRoundedRect(base, baseRadius, baseRadius);
    p.setPen(Qt::NoPen);
    for (int x : {-1, 1}) {
        for (int y : {-1, 1}) {
            p.save();
            p.translate(frame.center() + QPointF(x * frame.width()/2, y * frame.height()/2));
            p.scale(-x * side, -y * side);
            p.setPen(QPen(gold, .018));
            p.drawPolyline(QPolygonF{{.04,.83},{.04,.31},{.31,.04},{.83,.04}});
            p.translate(.077,.077);
            p.rotate(45);
            p.setBrush(metal);
            p.drawPolygon(QPolygonF{{0,-.25},{.16,0},{0,.25},{-.16,0}});
            p.setPen(Qt::NoPen);
            p.setBrush(blue);
            p.drawPolygon(QPolygonF{{0,-.19},{.113,0},{0,.19},{-.113,0}});
            p.setBrush(frost);
            p.drawPolygon(QPolygonF{{0,-.19},{0,.01},{-.113,0}});
            p.setBrush(ice);
            p.drawPolygon(QPolygonF{{0,.01},{0,.19},{.113,0}});
            p.restore();
        }
    }

    QPainterPath mask;
    mask.addRoundedRect(grid, radius, radius);
    p.fillPath(mask, Theme::squares[0]);
    p.setClipPath(mask);
    for (int row = 0; row < ROW; ++row) {
        for (int col = 0; col < COL; ++col) {
            const QRectF cell = cellRect(grid, row, col);
            if ((row + col) % 2)
                p.fillRect(cell, Theme::squares[1]);
            if (selected_ && sameCell(*selected_, {row, col}))
                p.fillRect(cell, Theme::selectedFill);
            else if (const double progress = hoverProgress({row, col}); progress > 0) {
                QColor fill = Theme::hoverFill;
                fill.setAlphaF(fill.alphaF() * progress);
                p.fillRect(cell, fill);
            }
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

    if (selected_) {
        const QRectF cell = cellRect(grid, selected_->row, selected_->col);
        const double pad = qMax(width / 2 + Theme::selectionWidth / 2, side * Theme::selectionInset);
        const double r = side * Theme::selectionRadius;
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(Theme::selectionBorder, Theme::selectionWidth));
        p.drawRoundedRect(cell.adjusted(pad, pad, -pad, -pad), r, r);
    }

    const double inset = side * Theme::gemInset;
    for (int row = 0; row < ROW; ++row) {
        for (int col = 0; col < COL; ++col) {
            const QRectF cell = cellRect(grid, row, col);
            const Position pos{row, col};
            const int index = row * COL + col;
            if (blasts_.contains(index) || disappearing_.contains(index) || formingBombs_.contains(index) || fallCells_.contains(index))
                continue;
            if (motion_ && (sameCell(pos, motion_->from) || sameCell(pos, motion_->to)))
                continue;
            QRectF artwork = cell.adjusted(inset, inset, -inset, -inset);
            const double progress = hoverProgress(pos);
            const GemType type = board_.getGem(pos);
            if (progress > 0 && allowsGem(type) && !(selected_ && sameCell(*selected_, pos))) {
                const double scale = type == BOMB ? Theme::bombHoverScale : Theme::hoverScale;
                const double lift = type == BOMB ? Theme::bombLiftRatio : Theme::liftRatio;
                const double growth = artwork.width() * (scale - 1) * progress / 2;
                artwork.adjust(-growth, -growth, growth, growth);
                artwork.translate(0, -qMin(Theme::maxLift, side * lift) * progress);
            }
            drawGem(p, artwork, type);
        }
    }
    if (motion_)
        drawSwap(p, grid);
    if (!falls_.isEmpty())
        drawFalls(p, grid);
    if (eliminating()) {
        // Batch values are logical milliseconds, even in a slowed preview.
        const auto* batch = static_cast<QVariantAnimation*>(timeline_->animationAt(0));
        const double ms = batch->currentValue().toDouble();
        if (!disappearing_.isEmpty())
            drawShattering(p, grid, ms);
        for (const MatchLine& beam : beams_)
            drawBeam(p, grid, beam, ms);
        for (int index : blasts_)
            drawBlast(p, cellRect(grid, index / COL, index % COL), ms);
        for (auto it = formingBombs_.cbegin(); it != formingBombs_.cend(); ++it) {
            const QRectF cell = cellRect(grid, it.key() / COL, it.key() % COL);
            drawBombCreation(p, cell, it.value(), ms);
        }
    }
}
