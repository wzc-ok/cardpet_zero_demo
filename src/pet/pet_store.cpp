#include "pet_store.h"

#include <cstdlib>
#include <fstream>
#include <sstream>

#ifdef _WIN32
#include <windows.h>
#endif

namespace pet {
namespace {

std::filesystem::path user_data_root() {
#ifdef _WIN32
    if (const char* path = std::getenv("LOCALAPPDATA")) return path;
#endif
    if (const char* path = std::getenv("XDG_DATA_HOME")) {
        std::filesystem::path result(path);
        if (result.is_absolute()) return result;
    }
    if (const char* home = std::getenv("HOME")) {
        return std::filesystem::path(home) / ".local" / "share";
    }
    return std::filesystem::current_path();
}

bool parse_state(std::istream& input, const char* expected, State& state) {
    std::string marker;
    std::string species;
    int sleeping = 0;
    if (!(input >> marker >> species >> state.fullness >> state.energy >>
          state.mood >> sleeping >> state.updated_at)) return false;
    if (marker != "pet" || species != expected || sleeping < 0 || sleeping > 1) return false;
    if (state.fullness < 0 || state.fullness > 100 || state.energy < 0 ||
        state.energy > 100 || state.mood < 0 || state.mood > 100 ||
        state.updated_at < 0) return false;
    state.asleep = sleeping == 1;
    return true;
}

} // namespace

std::filesystem::path default_save_path() {
    return user_data_root() / "cardpet-zero" / "save.txt";
}

bool load_game(const std::filesystem::path& path, Game& game, std::string& error) {
    std::ifstream input(path);
    if (!input) {
        error = "No save file; starting a new game";
        return false;
    }
    std::string magic;
    std::string active_key;
    std::string active_value;
    std::string sound_key;
    int sound_value = 1;
    std::string imu_key;
    int imu_value = 1;
    std::string mic_key;
    int mic_value = 0;
    Game loaded;
    if (!(input >> magic >> active_key >> active_value) ||
        (magic != "CARDPET1" && magic != "CARDPET2" &&
         magic != "CARDPET3" && magic != "CARDPET4" && magic != "CARDPET5") ||
        active_key != "active" ||
        (active_value != "dog" && active_value != "cat" &&
         !(magic == "CARDPET5" && active_value == "hugo")) ||
        (magic != "CARDPET1" &&
         (!(input >> sound_key >> sound_value) || sound_key != "sound" ||
          sound_value < 0 || sound_value > 1)) ||
        ((magic == "CARDPET3" || magic == "CARDPET4" || magic == "CARDPET5") &&
         (!(input >> imu_key >> imu_value) || imu_key != "imu" ||
          imu_value < 0 || imu_value > 1)) ||
        ((magic == "CARDPET4" || magic == "CARDPET5") &&
         (!(input >> mic_key >> mic_value) || mic_key != "mic" ||
          mic_value < 0 || mic_value > 1)) ||
        !parse_state(input, "dog", loaded.pets[0]) ||
        !parse_state(input, "cat", loaded.pets[1]) ||
        (magic == "CARDPET5" && !parse_state(input, "hugo", loaded.pets[2]))) {
        error = "Invalid save file; starting with defaults";
        return false;
    }
    loaded.active = active_value == "hugo" ? Species::Hugo :
                    active_value == "cat" ? Species::Cat : Species::Dog;
    loaded.sound_enabled = sound_value == 1;
    loaded.imu_enabled = imu_value == 1;
    loaded.mic_enabled = mic_value == 1;
    game = loaded;
    return true;
}

bool save_game(const std::filesystem::path& path, const Game& game, std::string& error) {
    std::error_code ec;
    std::filesystem::create_directories(path.parent_path(), ec);
    if (ec) { error = ec.message(); return false; }
    const auto temporary = path.string() + ".tmp";
    {
        std::ofstream output(temporary, std::ios::trunc);
        if (!output) { error = "Cannot open temporary save file"; return false; }
        const char* names[] = {"dog", "cat", "hugo"};
        const auto active = static_cast<size_t>(game.active);
        if (active >= game.pets.size()) { error = "Invalid active pet"; return false; }
        output << "CARDPET5\nactive " << names[active]
               << "\nsound " << (game.sound_enabled ? 1 : 0)
               << "\nimu " << (game.imu_enabled ? 1 : 0)
               << "\nmic " << (game.mic_enabled ? 1 : 0) << '\n';
        for (size_t i = 0; i < game.pets.size(); ++i) {
            const auto& state = game.pets[i];
            output << "pet " << names[i] << ' '
                   << state.fullness << ' ' << state.energy << ' ' << state.mood << ' '
                   << (state.asleep ? 1 : 0) << ' ' << state.updated_at << '\n';
        }
        output.flush();
        if (!output) { error = "Failed to write save file"; return false; }
    }
#ifdef _WIN32
    if (!MoveFileExA(temporary.c_str(), path.string().c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        error = "Failed to replace save file";
        return false;
    }
#else
    std::filesystem::rename(temporary, path, ec);
    if (ec) { error = ec.message(); return false; }
#endif
    return true;
}

} // namespace pet
