#pragma once

#include "pet_state.h"

#include <filesystem>
#include <string>

namespace pet {

std::filesystem::path default_save_path();
bool load_game(const std::filesystem::path& path, Game& game, std::string& error);
bool save_game(const std::filesystem::path& path, const Game& game, std::string& error);

} // namespace pet
