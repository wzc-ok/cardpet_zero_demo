#include "pet_state.h"
#include "pet_store.h"

#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

int main() {
    pet::Game game;
    game.advance(100000);
    game.feed();
    assert(game.pets[0].fullness == 90);
    game.switch_to(pet::Species::Cat);
    game.sound_enabled = false;
    game.imu_enabled = false;
    game.mic_enabled = true;
    game.play();
    assert(game.pets[1].mood == 90);
    assert(game.pets[0].mood == 78);
    game.pets[1].energy = 1;
    game.toggle_sleep();
    assert(game.pets[1].asleep && game.pets[1].energy == 17);
    game.toggle_sleep();
    assert(!game.pets[1].asleep && game.pets[1].energy == 17);

    game.advance(100000 + 1800);
    game.advance(100000 + 3600);
    assert(game.pets[0].fullness == 88);
    assert(game.pets[1].fullness == 67);

    const auto path = std::filesystem::temp_directory_path() / "cardpet-smoke-save.txt";
    std::string error;
    assert(pet::save_game(path, game, error));
    pet::Game loaded;
    assert(pet::load_game(path, loaded, error));
    assert(loaded.active == pet::Species::Cat);
    assert(!loaded.sound_enabled);
    assert(!loaded.imu_enabled);
    assert(loaded.mic_enabled);
    assert(loaded.pets[0].fullness == game.pets[0].fullness);
    assert(loaded.pets[1].mood == game.pets[1].mood);
    game.switch_to(pet::Species::Hugo);
    game.feed();
    assert(game.pets[2].fullness == 88);
    assert(pet::save_game(path, game, error));
    assert(pet::load_game(path, loaded, error));
    assert(loaded.active == pet::Species::Hugo);
    assert(loaded.pets[2].fullness == 88);
    {
        std::ofstream previous(path, std::ios::trunc);
        previous << "CARDPET3\nactive dog\nsound 1\nimu 1\n"
                 << "pet dog 72 76 75 0 100000\n"
                 << "pet cat 72 76 75 0 100000\n";
    }
    assert(pet::load_game(path, loaded, error));
    assert(!loaded.mic_enabled);
    assert(loaded.pets[2].fullness == 72);
    {
        std::ofstream previous(path, std::ios::trunc);
        previous << "CARDPET4\nactive cat\nsound 0\nimu 1\nmic 1\n"
                 << "pet dog 61 62 63 0 100000\n"
                 << "pet cat 71 72 73 0 100000\n";
    }
    assert(pet::load_game(path, loaded, error));
    assert(loaded.active == pet::Species::Cat);
    assert(loaded.pets[0].fullness == 61);
    assert(loaded.pets[1].mood == 73);
    assert(loaded.pets[2].energy == 76);
    std::filesystem::remove(path);
    std::cout << "pet state smoke passed\n";
}
