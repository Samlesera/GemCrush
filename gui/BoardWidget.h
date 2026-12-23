#pragma once

#include "GameType.h"
#include <QWidget>
#include <QImage>
#include <QHash>
#include <QSet>
#include <QPointer>
#include <optional>

class Board;
class SoundManager;
class QVariantAnimation;
class QSequentialAnimationGroup;

class BoardWidget final : public QWidget
{
    Q_OBJECT
public:
    // The caller owns the board and must keep it alive for this widget.
    explicit BoardWidget(const Board& board, QWidget* parent = nullptr);

    enum class SwapMode { Forward, Reverse, RoundTrip };
    bool playSwap(Position from, Position to, GemType first, GemType second, SwapMode mode);
    void cancelSwap();
    void releaseSwapFrame();
    bool swapBusy() const { return motion_.has_value(); }

    bool playElimination(const Board& before, const Board& after);
    bool playFalling(const Board& before, const Board& after);
    bool playFilling(const Board& before, const Board& after);
    bool playGravity(const Board& beforeFall, const Board& afterFall, const Board& afterFill);
    bool animationBusy() const;
    void cancelAllAnimations();
    void setInputEnabled(bool enabled);
    enum class InputMode { Disabled, Normal, BombOnly };
    void setInputMode(InputMode mode);
    InputMode inputMode() const { return inputMode_; }
    void pauseAnimations();
    void resumeAnimations();
    bool animationsPaused() const { return paused_; }

signals:
    void animationsPausedChanged(bool paused);
    void swapRequested(Position from, Position to);
    void bombClicked(Position position);
    // Forward holds its final frame until releaseSwapFrame() acknowledges the handoff.
    void swapAnimationFinished();
    void eliminationAnimationFinished();
    void fallingAnimationFinished();
    void fillingAnimationFinished();
    void gravityAnimationFinished();

protected:
    bool event(QEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void paintEvent(QPaintEvent*) override;

private:
    SoundManager* sounds_;
    QRectF boardRect() const;
    static QRectF cellRect(const QRectF& grid, int row, int col);

    using Cell = std::optional<Position>;
    Cell positionAt(QPointF point) const;
    bool allowsGem(GemType type) const;
    void highlight(Cell& current, Cell next);
    void setHover(Cell next);
    void animateHover(Position cell, bool entering);
    double hoverProgress(Position cell) const;
    void clearHover();
    bool ordinary(Position pos) const;
    void clickCell(Position pos);
    void requestSwap(Position from, Position to);
    void resetSwap();
    void restoreHover();
    void clearInteraction();
    bool acceptsInput() const {
        return inputEnabled_ && inputMode_ != InputMode::Disabled && !paused_
            && !animationBusy() && isVisible() && isEnabled();
    }
    void syncPause();
    QPointer<QWidget> observedWindow_;
    bool manualPause_ = false;
    bool hidden_ = true;
    bool paused_ = true;
    void drawSwap(QPainter& painter, const QRectF& grid) const;

    struct Motion {
        Position from, to;
        GemType first, second;
        SwapMode mode;
        double progress;
        bool holding = false;
    };
    std::optional<Motion> motion_;
    QHash<int, GemType> disappearing_; // Row-major cell index -> original gem.
    QSet<int> blasts_;
    QHash<int, GemType> formingBombs_;
    QList<MatchLine> beams_;
    QHash<int, double> shatterDelays_;
    void prepareBeams(const Board& before);
    bool eliminating() const { return !blasts_.isEmpty() || !disappearing_.isEmpty() || !formingBombs_.isEmpty(); }
    void clearElimination();
    struct Fragment {
        QImage image;
        QPointF origin;
        QPointF travel;
        double spin;
    };
    QHash<GemType, QList<Fragment>> fragments_;
    static QList<Fragment> splitGem(GemType type);
    void drawShattering(QPainter& painter, const QRectF& grid, double ms) const;
    struct Fall {
        Position from, to;
        GemType type;
        int distance;
        double durationMs;
    };
    enum class GravityMode { Falling, Filling, Combined };
    static bool appendFalls(const Board& before, const Board& after, QList<Fall>& moves);
    static bool appendEntries(const Board& before, const Board& after, QList<Fall>& moves);
    GravityMode gravityMode_ = GravityMode::Falling;
    bool startGravity(QList<Fall> moves, GravityMode mode);
    QList<Fall> falls_;
    QSet<int> fallCells_;
    void clearFalls();
    void drawFalls(QPainter& painter, const QRectF& grid) const;
    void startBatch(int durationMs);
    QSequentialAnimationGroup* timeline_;

    const Board& board_;
    bool inputEnabled_ = true;
    InputMode inputMode_ = InputMode::Normal;
    Cell hovered_, selected_;
    QHash<int, QVariantAnimation*> transitions_;
    struct Press {
        Position cell;
        QPointF point;
        GemType type;
        bool dragged = false;
    };
    std::optional<Press> press_;
};
