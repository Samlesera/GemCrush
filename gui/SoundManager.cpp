#include "SoundManager.h"
#include <QSoundEffect>
#include <QUrl>

SoundManager::SoundManager(QObject* parent) : QObject(parent)
{
    constexpr float volume = 0.45f;
    const char* names[Count] = {"match", "beam", "bomb_create", "bomb_explode"};
    for (int i = 0; i < Count; ++i) {
        auto* sound = new QSoundEffect(this);
        effects_[i] = sound;
        sound->setVolume(volume);
        sound->setSource(QUrl(QStringLiteral("qrc:/audio/%1.wav").arg(names[i])));
    }
}

void SoundManager::play(Effect effect)
{
    stop();
    auto* sound = effects_[effect];
    // Skip unavailable samples rather than playing them late.
    if (sound->status() == QSoundEffect::Ready)
        sound->play();
}

void SoundManager::stop()
{
    for (auto* sound : effects_)
        if (sound->isPlaying())
            sound->stop();
}
