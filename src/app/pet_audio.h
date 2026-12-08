#pragma once

#include "asset_manager.h"
#include "pet_state.h"

namespace app {

class PetAudio {
public:
    explicit PetAudio(AssetManager& assets) : assets_(assets) {}
    void play_call(pet::Species species) const;
    void play_clap(pet::Species species) const;
    void play_dizzy() const;
    void play_feed() const;
    void play_sleep() const;

private:
    void play_file(const char* name) const;
    AssetManager& assets_;
};

} // namespace app
