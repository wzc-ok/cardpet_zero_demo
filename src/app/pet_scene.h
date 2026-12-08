#pragma once

#include "asset_manager.h"
#include "pet_audio.h"
#include "pet_state.h"
#include "imu_shake.h"
#include "mic_clap.h"
#include "lvgl.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

namespace app {

class PetScene {
public:
    PetScene(AssetManager& assets, bool& running, bool preview_mode = false);
    ~PetScene();

    PetScene(const PetScene&) = delete;
    PetScene& operator=(const PetScene&) = delete;

    lv_obj_t* root() const { return root_; }
    void preview_cat();
    void preview_hugo();
    void preview_choose(pet::Species species = pet::Species::Dog);
    void preview_help();
    void preview_reaction(pet::Species species, pet::Action action);

private:
    enum class Page { Home, Choose, Help };

    static bool on_key(uint32_t key, const char* name, bool held, void* context);
    static void on_timer(lv_timer_t* timer);
    bool handle_key(uint32_t key);
    void tick();
    void build();
    void render();
    void show_page(Page page);
    void play(pet::Action action, const char* status_override = nullptr);
    void play_sound(pet::Action action);
    void persist();
    void update_frame();
    void update_choose_preview();
    lv_obj_t* make_label(lv_obj_t* parent, int x, int y, const char* text,
                         uint32_t color, uint32_t size = 12);
    lv_obj_t* make_bar(lv_obj_t* parent, int y, const char* caption, uint32_t color,
                       int x = 227, int width = 76);

    AssetManager& assets_;
    PetAudio audio_;
    platform::ImuShake imu_;
    platform::MicClap mic_;
    platform::ImuShake::Motion pending_motion_{platform::ImuShake::Motion::None};
    uint32_t pending_motion_at_{0};
    bool& running_;
    bool preview_mode_{false};
    pet::Game game_;
    Page page_{Page::Home};
    pet::Species selected_{pet::Species::Dog};
    pet::Action action_{pet::Action::Idle};
    const char* status_override_{nullptr};
    uint32_t action_start_{0};
    uint32_t last_interaction_{0};
    uint32_t last_clock_check_{0};
    unsigned frame_{0};
    lv_obj_t* root_{nullptr};
    lv_obj_t* home_{nullptr};
    lv_obj_t* classic_home_{nullptr};
    lv_obj_t* hugo_home_{nullptr};
    lv_obj_t* choose_{nullptr};
    lv_obj_t* help_{nullptr};
    lv_obj_t* image_{nullptr};
    lv_obj_t* name_{nullptr};
    lv_obj_t* species_text_{nullptr};
    lv_obj_t* stage_{nullptr};
    lv_obj_t* hugo_image_{nullptr};
    lv_obj_t* hugo_status_{nullptr};
    lv_obj_t* hugo_mood_text_{nullptr};
    lv_obj_t* sound_indicator_{nullptr};
    lv_obj_t* mood_text_{nullptr};
    lv_obj_t* choose_dog_{nullptr};
    lv_obj_t* choose_cat_{nullptr};
    lv_obj_t* choose_hugo_{nullptr};
    lv_obj_t* choose_dog_avatar_{nullptr};
    lv_obj_t* choose_cat_avatar_{nullptr};
    lv_obj_t* choose_hugo_avatar_{nullptr};
    lv_obj_t* choose_image_{nullptr};
    lv_obj_t* choose_caption_{nullptr};
    lv_obj_t* sound_text_{nullptr};
    lv_obj_t* imu_text_{nullptr};
    lv_obj_t* mic_text_{nullptr};
    lv_obj_t* sound_tile_{nullptr};
    lv_obj_t* imu_tile_{nullptr};
    lv_obj_t* mic_tile_{nullptr};
    lv_obj_t* status_{nullptr};
    std::array<lv_obj_t*, 3> bars_{};
    std::array<lv_obj_t*, 3> hugo_bars_{};
    lv_timer_t* timer_{nullptr};
    std::array<std::string, 3> avatar_paths_{};
    std::string hugo_choose_path_{};
    std::array<std::array<std::array<std::string, 6>,
                          static_cast<std::size_t>(pet::Action::Count)>, 3> frames_{};
};

} // namespace app
