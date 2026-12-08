#pragma once

#include <array>
#include <cstdint>
#include <string>

namespace pet {

enum class Species : unsigned { Dog = 0, Cat = 1, Hugo = 2, Count };
enum class Action : unsigned { Idle = 0, Happy, Eat, Play, Sleep, Call, Dizzy, Count };

struct State {
    int fullness{72};
    int energy{76};
    int mood{75};
    bool asleep{false};
    std::int64_t updated_at{0};
};

struct Game {
    Species active{Species::Dog};
    bool sound_enabled{true};
    bool imu_enabled{true};
    bool mic_enabled{false};
    std::array<State, 3> pets{};

    State& current();
    const State& current() const;
    void advance(std::int64_t now);
    void feed();
    void play();
    void toggle_sleep();
    void switch_to(Species species);
};

const char* species_name(Species species);
const char* action_name(Action action);
int clamp_stat(int value);

} // namespace pet
