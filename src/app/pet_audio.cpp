#include "pet_audio.h"

#include <filesystem>

#ifdef _WIN32
#include <windows.h>
#include <mmsystem.h>
#else
#include <csignal>
#include <unistd.h>
#endif

namespace app {

void PetAudio::play_file(const char* name) const {
    const auto path = assets_.resolve(std::filesystem::path("audio") / name);
    if (!std::filesystem::is_regular_file(path)) return;
#ifdef _WIN32
    PlaySoundW(path.wstring().c_str(), nullptr,
               SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
#else
    // CardputerZero uses PipeWire/PulseAudio for the built-in ES8389 speaker.
    // ALSA's default device can point at HDMI even when the speaker is active.
    static const bool reap_children = [] {
        std::signal(SIGCHLD, SIG_IGN);
        return true;
    }();
    (void)reap_children;
    const auto child = fork();
    if (child == 0) {
        const auto filename = path.string();
        execlp("paplay", "paplay", filename.c_str(), static_cast<char*>(nullptr));
        execlp("aplay", "aplay", "-q", filename.c_str(), static_cast<char*>(nullptr));
        _exit(127);
    }
#endif
}

void PetAudio::play_call(pet::Species species) const {
    play_file(species == pet::Species::Dog ? "dog.wav" :
              species == pet::Species::Cat ? "cat.wav" : "hugo.wav");
}

void PetAudio::play_clap(pet::Species species) const {
    play_file(species == pet::Species::Dog ? "dog_clap.wav" :
              species == pet::Species::Cat ? "cat_clap.wav" : "hugo_clap.wav");
}

void PetAudio::play_dizzy() const { play_file("dizzy.wav"); }

void PetAudio::play_feed() const { play_file("feed.wav"); }
void PetAudio::play_sleep() const { play_file("sleep.wav"); }

} // namespace app
