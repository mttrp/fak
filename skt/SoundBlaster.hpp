//
// Created by metatropeas on 8/4/26.
//

#pragma once

#include <SFML/Audio.hpp>

#define SOUNDS_X_LIST \

namespace sdb {
#define X(snd) inline sf::SoundBuffer snd;
SOUNDS_X_LIST
#undef X
}

namespace skt {

struct SoundStream {
    sf::Sound sound;
    // If a stream is not shared, SoundBlaster will delete its resources automatically as soon
    // as its sound stops playing.
    // Otherwise, resource control is up to the one who requested the stream.
    bool shared = false;
};

class SoundBlaster {
    std::vector<SoundStream*> streams;

public:
    static void preload();
    void update();

    float masterVolume = 60.0f;

    SoundStream* play(const sf::SoundBuffer& buf, bool shared);
    SoundStream* playLooped(const sf::SoundBuffer& buf, bool shared);
};

inline SoundBlaster sound_blaster;

} // skt
