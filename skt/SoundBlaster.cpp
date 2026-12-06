//
// Created by metatropeas on 8/4/26.
//

#include "SoundBlaster.hpp"

#include "core/fs.hpp"
#include "core/kernel.hpp"
#include "io/log.hpp"

namespace skt {

#define SDB_PUSH(name) targets.emplace_back(&sdb::name, #name)
void SoundBlaster::preload() {
    std::vector<std::pair<sf::SoundBuffer*, std::string>> targets;

#define X(snd) SDB_PUSH(snd);
    SOUNDS_X_LIST
#undef X

    for (auto& pair : targets) {
        if (!pair.first->loadFromFile(DATAPATH("snd/" + pair.second + ".wav").string()))
            core::kernel::panic("Failed to load sound " + pair.second);
    }
}

void SoundBlaster::update() {
    for (int i = 0; i < streams.size(); ++i) {
        if (streams[i]->sound.getStatus() == sf::Sound::Stopped) {
            if (!streams[i]->shared)
                delete streams[i];
            streams.erase(streams.begin() + i);
            i--;
        }
    }
}

SoundStream * SoundBlaster::play(const sf::SoundBuffer &buf, bool shared) {
    auto* stream = new SoundStream;
    stream->sound.setVolume(masterVolume);
    stream->sound.setBuffer(buf);
    stream->sound.play();
    stream->shared = shared;
    streams.push_back(stream);
    return stream;
}

SoundStream * SoundBlaster::playLooped(const sf::SoundBuffer &buf, bool shared) {
    auto* stream = new SoundStream;
    stream->sound.setVolume(masterVolume);
    stream->sound.setBuffer(buf);
    stream->sound.setLoop(true);
    stream->sound.play();
    stream->shared = shared;
    streams.push_back(stream);
    return stream;
}
} // skt