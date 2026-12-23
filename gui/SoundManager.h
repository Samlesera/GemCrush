#pragma once

#include <QObject>
#include <array>

class QSoundEffect;

class SoundManager final : public QObject
{
public:
    enum Effect { Match, Beam, Create, Explode, Count };
    explicit SoundManager(QObject* parent);
    void play(Effect effect);
    void stop();

private:
    std::array<QSoundEffect*, Count> effects_{};
};
