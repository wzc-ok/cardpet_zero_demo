#include "pet_state.h"

#include <algorithm>

namespace pet {
namespace {

constexpr std::int64_t kHour = 3600;
constexpr std::int64_t kMaxOfflineSeconds = 24 * kHour;

int index(Species species) { return static_cast<int>(species); }

} // namespace

int clamp_stat(int value) { return std::clamp(value, 0, 100); }

State& Game::current() { return pets[index(active)]; }
const State& Game::current() const { return pets[index(active)]; }

void Game::advance(std::int64_t now) {
    for (auto& state : pets) {
        if (state.updated_at <= 0 || now <= state.updated_at) {
            state.updated_at = now;
            continue;
        }
        const auto real_elapsed = now - state.updated_at;
        const auto elapsed = std::min(real_elapsed, kMaxOfflineSeconds);
        const int hours = static_cast<int>(elapsed / kHour);
        if (hours > 0) {
            state.fullness = clamp_stat(state.fullness - 2 * hours);
            state.mood = clamp_stat(state.mood - hours);
            state.energy = clamp_stat(state.energy + (state.asleep ? 6 : -1) * hours);
        }
        if (real_elapsed > kMaxOfflineSeconds) state.updated_at = now;
        else state.updated_at += static_cast<std::int64_t>(hours) * kHour;
    }
}

void Game::feed() {
    auto& state = current();
    state.asleep = false;
    state.fullness = clamp_stat(state.fullness + 18);
    state.mood = clamp_stat(state.mood + 3);
}

void Game::play() {
    auto& state = current();
    state.asleep = false;
    if (state.energy < 8) return;
    state.energy = clamp_stat(state.energy - 8);
    state.fullness = clamp_stat(state.fullness - 3);
    state.mood = clamp_stat(state.mood + 15);
}

void Game::toggle_sleep() {
    auto& state = current();
    state.asleep = !state.asleep;
    if (state.asleep) state.energy = clamp_stat(state.energy + 16);
}

void Game::switch_to(Species species) { active = species; }

const char* species_name(Species species) {
    switch (species) {
        case Species::Dog: return "DOG";
        case Species::Cat: return "CAT";
        case Species::Hugo: return "HUGO";
        case Species::Count: break;
    }
    return "DOG";
}

const char* action_name(Action action) {
    switch (action) {
        case Action::Idle: return "idle";
        case Action::Happy: return "happy";
        case Action::Eat: return "eat";
        case Action::Play: return "play";
        case Action::Sleep: return "sleep";
        case Action::Call: return "call";
        case Action::Dizzy: return "dizzy";
        case Action::Count: break;
    }
    return "idle";
}

} // namespace pet
