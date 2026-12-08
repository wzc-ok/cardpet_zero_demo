#include "pet_scene.h"

#include "linux_input.h"
#include "pet_store.h"
#include "logger.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <string>
#include <tuple>

#ifndef APP_CONFIG_FILE
#define APP_CONFIG_FILE "cardpet-zero.conf"
#endif

namespace app {
namespace {

constexpr uint32_t kBackground = 0x172638;
constexpr uint32_t kPanel = 0x22384a;
constexpr uint32_t kText = 0xf4ead8;
constexpr uint32_t kMuted = 0xa9bac3;
constexpr uint32_t kDogAccent = 0xf6be76;
constexpr uint32_t kCatAccent = 0xc7b5ed;
constexpr uint32_t kHugoAccent = 0xd99b5c;
constexpr unsigned kFrameCount = 6;

lv_color_t color(uint32_t hex) { return lv_color_hex(hex); }
int species_index(pet::Species species) { return static_cast<int>(species); }
int action_index(pet::Action action) { return static_cast<int>(action); }
uint32_t accent(pet::Species species) {
    switch (species) {
        case pet::Species::Dog: return kDogAccent;
        case pet::Species::Cat: return kCatAccent;
        case pet::Species::Hugo: return kHugoAccent;
        case pet::Species::Count: break;
    }
    return kDogAccent;
}

const char* species_folder(int species) {
    constexpr const char* folders[] = {"dog", "cat", "hugo"};
    return folders[species];
}

const char* call_status(pet::Species species) {
    return species == pet::Species::Cat ? "MEOW MEOW" : "WOOF WOOF";
}

void clean(lv_obj_t* object) {
    lv_obj_remove_style_all(object);
    lv_obj_clear_flag(object, LV_OBJ_FLAG_SCROLLABLE);
}

} // namespace

PetScene::PetScene(AssetManager& assets, bool& running, bool preview_mode)
    : assets_(assets), audio_(assets), running_(running), preview_mode_(preview_mode) {
    std::string error;
    if (!pet::load_game(pet::default_save_path(), game_, error)) {
        LOG_INFO("{}", error);
        std::ifstream defaults(APP_CONFIG_FILE);
        std::string line;
        while (std::getline(defaults, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line == "sound=no" || line == "sound=false") game_.sound_enabled = false;
        }
    }
    game_.advance(static_cast<std::int64_t>(std::time(nullptr)));
    selected_ = game_.active;
    action_ = game_.current().asleep ? pet::Action::Sleep : pet::Action::Idle;
    for (int species = 0; species < 3; ++species) {
        for (int action = 0; action < static_cast<int>(pet::Action::Count); ++action) {
            for (unsigned frame = 0; frame < kFrameCount; ++frame) {
                const auto motion = static_cast<pet::Action>(action);
                char filename[64];
                std::snprintf(filename, sizeof(filename), "images/pets/%s/%s_%02u.png",
                              species_folder(species), pet::action_name(motion), frame);
                const auto path = assets_.resolve(filename);
                if (path.empty()) {
                    LOG_WARN("missing sprite: {}", filename);
                } else {
                    frames_[species][action][frame] = "A:" + path.string();
                }
            }
        }
        const auto avatar = assets_.resolve(std::string("images/pets/") +
                                            species_folder(species) +
                                            "/avatar.png");
        if (!avatar.empty()) avatar_paths_[species] = "A:" + avatar.string();
    }
    const auto choose_image = assets_.resolve("images/pets/hugo/choose.png");
    if (!choose_image.empty()) hugo_choose_path_ = "A:" + choose_image.string();
    build();
    render();
    if (!preview_mode_) mic_.set_enabled(game_.mic_enabled);
    platform::set_global_key_listener(on_key, this);
    timer_ = lv_timer_create(on_timer, 125, this);
}

PetScene::~PetScene() {
    persist();
    platform::clear_global_key_listener(on_key, this);
    if (timer_) lv_timer_delete(timer_);
}

void PetScene::preview_cat() {
    if (!preview_mode_) return;
    game_.switch_to(pet::Species::Cat);
    action_ = game_.current().asleep ? pet::Action::Sleep : pet::Action::Idle;
    frame_ = 0;
    render();
}

void PetScene::preview_hugo() {
    if (!preview_mode_) return;
    game_.switch_to(pet::Species::Hugo);
    action_ = game_.current().asleep ? pet::Action::Sleep : pet::Action::Idle;
    frame_ = 0;
    render();
}

void PetScene::preview_choose(pet::Species species) {
    if (!preview_mode_) return;
    selected_ = species;
    show_page(Page::Choose);
}

void PetScene::preview_help() {
    if (preview_mode_) show_page(Page::Help);
}

void PetScene::preview_reaction(pet::Species species, pet::Action action) {
    if (!preview_mode_) return;
    game_.switch_to(species);
    game_.current().asleep = action == pet::Action::Sleep;
    play(action, action == pet::Action::Call ? call_status(species) :
         action == pet::Action::Dizzy ? "DIZZY!" : nullptr);
    if (action == pet::Action::Call) frame_ = 1;
    render();
}

lv_obj_t* PetScene::make_label(lv_obj_t* parent, int x, int y, const char* text,
                                uint32_t text_color, uint32_t size) {
    auto* label = lv_label_create(parent);
    lv_label_set_text(label, text);
    lv_obj_set_pos(label, x, y);
    auto* font = assets_.load_standard_font(size, StandardFontWeight::Regular);
    if (font) lv_obj_set_style_text_font(label, font, 0);
    lv_obj_set_style_text_color(label, color(text_color), 0);
    return label;
}

lv_obj_t* PetScene::make_bar(lv_obj_t* parent, int y, const char* caption,
                             uint32_t bar_color, int x, int width) {
    make_label(parent, x, y, caption, kMuted, 10);
    auto* bar = lv_bar_create(parent);
    lv_obj_set_pos(bar, x, y + 14);
    lv_obj_set_size(bar, width, 6);
    lv_bar_set_range(bar, 0, 100);
    lv_obj_set_style_radius(bar, 3, 0);
    lv_obj_set_style_bg_color(bar, color(0x30475b), 0);
    lv_obj_set_style_bg_color(bar, color(bar_color), LV_PART_INDICATOR);
    lv_obj_set_style_radius(bar, 3, LV_PART_INDICATOR);
    return bar;
}

void PetScene::build() {
    root_ = lv_obj_create(nullptr);
    clean(root_);
    lv_obj_set_size(root_, 320, 170);
    lv_obj_set_style_bg_opa(root_, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(root_, color(kBackground), 0);

    home_ = lv_obj_create(root_);
    clean(home_);
    lv_obj_set_size(home_, 320, 170);
    auto* header = lv_obj_create(home_);
    clean(header);
    lv_obj_set_size(header, 320, 24);
    lv_obj_set_style_bg_opa(header, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(header, color(0x203447), 0);
    name_ = make_label(header, 12, 4, "CARDPET ZERO", kText, 12);
    sound_indicator_ = make_label(header, 222, 6, "SOUND ON", kMuted, 10);
    lv_obj_set_width(sound_indicator_, 86);
    lv_obj_set_style_text_align(sound_indicator_, LV_TEXT_ALIGN_RIGHT, 0);

    classic_home_ = lv_obj_create(home_);
    clean(classic_home_);
    lv_obj_set_size(classic_home_, 320, 170);
    auto* info = lv_obj_create(classic_home_);
    clean(info);
    lv_obj_set_pos(info, 10, 28);
    lv_obj_set_size(info, 74, 112);
    lv_obj_set_style_bg_opa(info, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(info, color(kPanel), 0);
    lv_obj_set_style_radius(info, 10, 0);
    make_label(info, 9, 9, "PET", kMuted, 9);
    species_text_ = make_label(info, 9, 27, "DOG", kDogAccent, 18);
    mood_text_ = make_label(info, 9, 57, "HAPPY", kDogAccent, 11);
    make_label(info, 9, 83, "YOUR", kMuted, 9);
    make_label(info, 9, 98, "FRIEND", kMuted, 9);

    stage_ = lv_obj_create(classic_home_);
    clean(stage_);
    lv_obj_set_pos(stage_, 92, 27);
    lv_obj_set_size(stage_, 120, 113);
    lv_obj_set_style_bg_opa(stage_, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(stage_, color(kPanel), 0);
    lv_obj_set_style_radius(stage_, 12, 0);
    lv_obj_set_style_border_width(stage_, 1, 0);
    lv_obj_set_style_border_color(stage_, color(kDogAccent), 0);
    image_ = lv_image_create(stage_);
    lv_image_set_scale(image_, 220);
    lv_obj_set_pos(image_, 12, 4);
    status_ = make_label(stage_, 0, 94, "IDLE", kMuted, 10);
    lv_obj_set_width(status_, 120);
    lv_obj_set_style_text_align(status_, LV_TEXT_ALIGN_CENTER, 0);

    auto* stat_panel = lv_obj_create(classic_home_);
    clean(stat_panel);
    lv_obj_set_pos(stat_panel, 220, 28);
    lv_obj_set_size(stat_panel, 90, 112);
    lv_obj_set_style_bg_opa(stat_panel, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(stat_panel, color(kPanel), 0);
    lv_obj_set_style_radius(stat_panel, 10, 0);
    bars_[0] = make_bar(classic_home_, 38, "FULL", 0xf2b96d);
    bars_[1] = make_bar(classic_home_, 70, "ENERGY", 0x91c9bb);
    bars_[2] = make_bar(classic_home_, 102, "MOOD", 0xd4a9d8);

    hugo_home_ = lv_obj_create(home_);
    clean(hugo_home_);
    lv_obj_set_size(hugo_home_, 320, 170);
    auto* hugo_stage = lv_obj_create(hugo_home_);
    clean(hugo_stage);
    lv_obj_set_pos(hugo_stage, 8, 27);
    lv_obj_set_size(hugo_stage, 184, 114);
    lv_obj_set_style_bg_opa(hugo_stage, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(hugo_stage, color(kPanel), 0);
    lv_obj_set_style_border_width(hugo_stage, 1, 0);
    lv_obj_set_style_border_color(hugo_stage, color(kHugoAccent), 0);
    hugo_image_ = lv_image_create(hugo_stage);
    lv_image_set_scale(hugo_image_, 256);
    lv_obj_set_pos(hugo_image_, 0, 0);

    auto* hugo_stats = lv_obj_create(hugo_home_);
    clean(hugo_stats);
    lv_obj_set_pos(hugo_stats, 199, 27);
    lv_obj_set_size(hugo_stats, 112, 114);
    lv_obj_set_style_bg_opa(hugo_stats, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(hugo_stats, color(kPanel), 0);
    make_label(hugo_stats, 8, 3, "HUGO", kHugoAccent, 16);
    hugo_mood_text_ = make_label(hugo_stats, 8, 23, "HAPPY", kText, 10);
    hugo_bars_[0] = make_bar(hugo_home_, 64, "FULL", 0xf2b96d, 207, 95);
    hugo_bars_[1] = make_bar(hugo_home_, 84, "ENERGY", 0x91c9bb, 207, 95);
    hugo_bars_[2] = make_bar(hugo_home_, 104, "MOOD", 0xd4a9d8, 207, 95);
    hugo_status_ = make_label(hugo_stats, 8, 100, "IDLE", kHugoAccent, 9);
    lv_obj_set_width(hugo_status_, 95);
    lv_label_set_long_mode(hugo_status_, LV_LABEL_LONG_CLIP);
    lv_obj_add_flag(hugo_home_, LV_OBJ_FLAG_HIDDEN);

    auto make_footer = [&](lv_obj_t* page, const char* text, uint32_t font_size,
                           const char* second_line) {
        auto* footer = lv_obj_create(page);
        clean(footer);
        lv_obj_set_pos(footer, 0, 145);
        lv_obj_set_size(footer, 320, 25);
        lv_obj_set_style_bg_opa(footer, LV_OPA_COVER, 0);
        lv_obj_set_style_bg_color(footer, color(0x283f50), 0);
        if (text) {
            auto* label = make_label(footer, 0, second_line ? 0 : 6,
                                     text, kText, font_size);
            lv_obj_set_width(label, 320);
            lv_label_set_long_mode(label, LV_LABEL_LONG_CLIP);
            lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
        }
        if (second_line) {
            auto* second = make_label(footer, 0, 12, second_line, kText, font_size);
            lv_obj_set_width(second, 320);
            lv_label_set_long_mode(second, LV_LABEL_LONG_CLIP);
            lv_obj_set_style_text_align(second, LV_TEXT_ALIGN_CENTER, 0);
        }
        return footer;
    };
    auto* home_footer = make_footer(home_, nullptr, 9, nullptr);
    const char* home_keys[] = {"F FEED", "P PLAY", "S SLEEP", "M PETS", "H HELP"};
    const int home_edges[] = {0, 62, 124, 196, 258, 320};
    for (int i = 0; i < 5; ++i) {
        auto* label = make_label(home_footer, home_edges[i], 6, home_keys[i], kText, 9);
        lv_obj_set_width(label, home_edges[i + 1] - home_edges[i]);
        lv_label_set_long_mode(label, LV_LABEL_LONG_CLIP);
        lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
    }

    choose_ = lv_obj_create(root_);
    clean(choose_);
    lv_obj_set_size(choose_, 320, 170);
    lv_obj_set_style_bg_opa(choose_, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(choose_, color(kBackground), 0);
    make_label(choose_, 13, 8, "PICK YOUR PET", kText, 14);
    choose_dog_ = lv_obj_create(choose_);
    clean(choose_dog_);
    lv_obj_set_pos(choose_dog_, 12, 32);
    lv_obj_set_size(choose_dog_, 150, 31);
    lv_obj_set_style_radius(choose_dog_, 8, 0);
    choose_dog_avatar_ = lv_image_create(choose_dog_);
    lv_image_set_scale(choose_dog_avatar_, 220);
    lv_obj_set_pos(choose_dog_avatar_, 8, 2);
    if (!avatar_paths_[0].empty())
        lv_image_set_src(choose_dog_avatar_, avatar_paths_[0].c_str());
    make_label(choose_dog_, 43, 6, "DOG", kText, 14);

    choose_cat_ = lv_obj_create(choose_);
    clean(choose_cat_);
    lv_obj_set_pos(choose_cat_, 12, 68);
    lv_obj_set_size(choose_cat_, 150, 31);
    lv_obj_set_style_radius(choose_cat_, 8, 0);
    choose_cat_avatar_ = lv_image_create(choose_cat_);
    lv_image_set_scale(choose_cat_avatar_, 220);
    lv_obj_set_pos(choose_cat_avatar_, 8, 2);
    if (!avatar_paths_[1].empty())
        lv_image_set_src(choose_cat_avatar_, avatar_paths_[1].c_str());
    make_label(choose_cat_, 43, 6, "CAT", kText, 14);

    choose_hugo_ = lv_obj_create(choose_);
    clean(choose_hugo_);
    lv_obj_set_pos(choose_hugo_, 12, 104);
    lv_obj_set_size(choose_hugo_, 150, 31);
    lv_obj_set_style_radius(choose_hugo_, 8, 0);
    choose_hugo_avatar_ = lv_image_create(choose_hugo_);
    lv_image_set_scale(choose_hugo_avatar_, 220);
    lv_obj_set_pos(choose_hugo_avatar_, 8, 2);
    if (!avatar_paths_[2].empty())
        lv_image_set_src(choose_hugo_avatar_, avatar_paths_[2].c_str());
    make_label(choose_hugo_, 43, 6, "HUGO", kText, 14);

    auto* preview = lv_obj_create(choose_);
    clean(preview);
    lv_obj_set_pos(preview, 174, 28);
    lv_obj_set_size(preview, 134, 113);
    lv_obj_set_style_bg_opa(preview, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(preview, color(kPanel), 0);
    lv_obj_set_style_radius(preview, 10, 0);
    choose_image_ = lv_image_create(preview);
    lv_image_set_scale(choose_image_, 220);
    lv_obj_set_pos(choose_image_, 19, 4);
    choose_caption_ = make_label(preview, 0, 94, "DOG", kDogAccent, 10);
    lv_obj_set_width(choose_caption_, 134);
    lv_obj_set_style_text_align(choose_caption_, LV_TEXT_ALIGN_CENTER, 0);

    make_footer(choose_, "UP/DOWN SELECT   ENTER OK   ESC BACK", 10, nullptr);
    lv_obj_add_flag(choose_, LV_OBJ_FLAG_HIDDEN);

    help_ = lv_obj_create(root_);
    clean(help_);
    lv_obj_set_size(help_, 320, 170);
    lv_obj_set_style_bg_opa(help_, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(help_, color(kBackground), 0);
    make_label(help_, 13, 8, "HOW TO PLAY", kText, 14);
    auto* key_panel = lv_obj_create(help_);
    clean(key_panel);
    lv_obj_set_pos(key_panel, 10, 31);
    lv_obj_set_size(key_panel, 168, 108);
    lv_obj_set_style_bg_opa(key_panel, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(key_panel, color(kPanel), 0);
    lv_obj_set_style_radius(key_panel, 9, 0);
    make_label(key_panel, 10, 7, "F FEED TO FILL", kDogAccent, 10);
    make_label(key_panel, 10, 31, "P PLAY TO CHEER", 0x91c9bb, 10);
    make_label(key_panel, 10, 55, "S SLEEP FOR ENERGY", 0xd4a9d8, 9);
    make_label(key_panel, 10, 79, "M CHANGE PET", kText, 10);

    auto make_toggle_tile = [&](int y) {
        auto* tile = lv_obj_create(help_);
        clean(tile);
        lv_obj_set_pos(tile, 186, y);
        lv_obj_set_size(tile, 122, 31);
        lv_obj_set_style_bg_opa(tile, LV_OPA_COVER, 0);
        lv_obj_set_style_bg_color(tile, color(kPanel), 0);
        lv_obj_set_style_radius(tile, 8, 0);
        lv_obj_set_style_border_width(tile, 1, 0);
        lv_obj_set_style_border_color(tile, color(0x425568), 0);
        return tile;
    };
    sound_tile_ = make_toggle_tile(31);
    imu_tile_ = make_toggle_tile(69);
    mic_tile_ = make_toggle_tile(107);
    sound_text_ = make_label(sound_tile_, 9, 7, "V SOUND ON", kMuted, 11);
    imu_text_ = make_label(imu_tile_, 9, 7, "I MOTION ON", kMuted, 11);
    mic_text_ = make_label(mic_tile_, 9, 7, "C CLAP OFF", kMuted, 11);
    make_footer(help_, "ESC BACK", 10, nullptr);
    lv_obj_add_flag(help_, LV_OBJ_FLAG_HIDDEN);
}

void PetScene::show_page(Page page) {
    page_ = page;
    lv_obj_add_flag(home_, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(choose_, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(help_, LV_OBJ_FLAG_HIDDEN);
    auto* active = page == Page::Home ? home_ : page == Page::Choose ? choose_ : help_;
    lv_obj_remove_flag(active, LV_OBJ_FLAG_HIDDEN);
    if (page == Page::Choose) {
        update_choose_preview();
    }
}

void PetScene::update_choose_preview() {
    lv_obj_t* rows[] = {choose_dog_, choose_cat_, choose_hugo_};
    for (int i = 0; i < 3; ++i) {
        auto* row = rows[i];
        const bool active = species_index(selected_) == i;
        lv_obj_set_style_bg_opa(row, LV_OPA_COVER, 0);
        lv_obj_set_style_bg_color(row, color(active ? 0x425568 : kPanel), 0);
        lv_obj_set_style_border_width(row, active ? 2 : 0, 0);
        lv_obj_set_style_border_color(row, color(accent(static_cast<pet::Species>(i))), 0);
    }
    if (selected_ == pet::Species::Hugo) {
        lv_image_set_scale(choose_image_, 256);
        lv_obj_set_pos(choose_image_, 0, 0);
        if (!hugo_choose_path_.empty())
            lv_image_set_src(choose_image_, hugo_choose_path_.c_str());
        lv_label_set_text(choose_caption_, "HUGO  /  BRAVE");
    } else {
        lv_image_set_scale(choose_image_, 220);
        lv_obj_set_pos(choose_image_, 19, 4);
        const auto& path = frames_[species_index(selected_)][action_index(pet::Action::Idle)]
                                  [frame_ % kFrameCount];
        if (!path.empty()) lv_image_set_src(choose_image_, path.c_str());
        lv_label_set_text(choose_caption_, selected_ == pet::Species::Dog ?
                          "DOG  /  PLAYFUL" : "CAT  /  CURIOUS");
    }
    lv_obj_set_style_text_color(choose_caption_, color(accent(selected_)), 0);
}

void PetScene::render() {
    const auto& state = game_.current();
    const bool hugo = game_.active == pet::Species::Hugo;
    if (hugo) {
        lv_obj_add_flag(classic_home_, LV_OBJ_FLAG_HIDDEN);
        lv_obj_remove_flag(hugo_home_, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_remove_flag(classic_home_, LV_OBJ_FLAG_HIDDEN);
        lv_obj_add_flag(hugo_home_, LV_OBJ_FLAG_HIDDEN);
    }
    lv_label_set_text(name_, hugo ? "CARDPET ZERO / HUGO" : "CARDPET ZERO");
    lv_label_set_text(species_text_, pet::species_name(game_.active));
    lv_obj_set_style_text_color(species_text_, color(accent(game_.active)), 0);
    lv_obj_set_style_border_color(stage_, color(accent(game_.active)), 0);
    lv_label_set_text(sound_indicator_, game_.sound_enabled ? "SOUND ON" : "SOUND OFF");
    lv_obj_set_style_text_color(sound_indicator_,
                                color(game_.sound_enabled ? 0x91c9bb : kMuted), 0);
    const char* mood = state.asleep ? "DREAMING" :
                       state.energy < 20 ? "TIRED" :
                       state.fullness < 25 ? "HUNGRY" :
                       state.mood >= 65 ? "HAPPY" : "HELLO";
    lv_label_set_text(mood_text_, mood);
    lv_label_set_text(hugo_mood_text_, mood);
    lv_obj_set_style_text_color(mood_text_, color(accent(game_.active)), 0);
    lv_bar_set_value(bars_[0], state.fullness, LV_ANIM_OFF);
    lv_bar_set_value(bars_[1], state.energy, LV_ANIM_OFF);
    lv_bar_set_value(bars_[2], state.mood, LV_ANIM_OFF);
    lv_bar_set_value(hugo_bars_[0], state.fullness, LV_ANIM_OFF);
    lv_bar_set_value(hugo_bars_[1], state.energy, LV_ANIM_OFF);
    lv_bar_set_value(hugo_bars_[2], state.mood, LV_ANIM_OFF);
    lv_label_set_text(sound_text_, game_.sound_enabled ? "V SOUND ON" : "V SOUND OFF");
    lv_label_set_text(imu_text_, !imu_.available() ? "I NO MOTION" :
                      game_.imu_enabled ? "I MOTION ON" : "I MOTION OFF");
    lv_label_set_text(mic_text_, !mic_.available() ? "C NO MIC" :
                      game_.mic_enabled ? "C CLAP ON" : "C CLAP OFF");
    for (auto [text, tile, enabled] : {
             std::tuple{sound_text_, sound_tile_, game_.sound_enabled},
             std::tuple{imu_text_, imu_tile_, imu_.available() && game_.imu_enabled},
             std::tuple{mic_text_, mic_tile_, mic_.available() && game_.mic_enabled}}) {
        lv_obj_set_style_text_color(text, color(enabled ? 0x91c9bb : kMuted), 0);
        lv_obj_set_style_border_color(tile, color(enabled ? 0x91c9bb : 0x425568), 0);
    }
    update_frame();
}

void PetScene::update_frame() {
    const auto species = species_index(game_.active);
    const auto action = action_index(action_);
    const auto& path = frames_[species][action][frame_ % kFrameCount];
    if (!path.empty())
        lv_image_set_src(game_.active == pet::Species::Hugo ? hugo_image_ : image_, path.c_str());
    const char* label = "IDLE";
    switch (action_) {
        case pet::Action::Happy: label = "HAPPY"; break;
        case pet::Action::Eat: label = "EATING"; break;
        case pet::Action::Play: label = "PLAYING"; break;
        case pet::Action::Sleep: label = "SLEEPING"; break;
        case pet::Action::Call: label = "CALLING"; break;
        case pet::Action::Dizzy: label = "DIZZY"; break;
        case pet::Action::Count: break;
        case pet::Action::Idle: break;
    }
    lv_label_set_text(status_, status_override_ ? status_override_ : label);
    lv_label_set_text(hugo_status_, status_override_ ? status_override_ : label);
    lv_obj_set_style_text_color(status_,
                                color(action_ == pet::Action::Call ? accent(game_.active) :
                                      action_ == pet::Action::Dizzy ? 0xffdf9d : kMuted), 0);
    lv_obj_set_style_text_color(hugo_status_,
                                color(action_ == pet::Action::Dizzy ? 0xffdf9d : kHugoAccent), 0);
}

void PetScene::play(pet::Action action, const char* status_override) {
    action_ = action;
    status_override_ = status_override;
    action_start_ = lv_tick_get();
    frame_ = 0;
    update_frame();
}

void PetScene::play_sound(pet::Action action) {
    if (!game_.sound_enabled) return;
    mic_.suppress_for(lv_tick_get(), action == pet::Action::Call ? 1600 : 800);
    if (action == pet::Action::Eat) audio_.play_feed();
    else if (action == pet::Action::Sleep) audio_.play_sleep();
    else if (action == pet::Action::Call) audio_.play_clap(game_.active);
    else if (action == pet::Action::Dizzy) audio_.play_dizzy();
    else audio_.play_call(game_.active);
}

void PetScene::persist() {
    if (preview_mode_) return;
    std::string error;
    if (!pet::save_game(pet::default_save_path(), game_, error)) {
        LOG_WARN("save failed: {}", error);
    }
}

bool PetScene::on_key(uint32_t key, const char*, bool held, void* context) {
    auto* scene = static_cast<PetScene*>(context);
    return scene && (held || scene->handle_key(key));
}

bool PetScene::handle_key(uint32_t key) {
    if (key == LV_KEY_ESC) {
        if (page_ == Page::Home) running_ = false;
        else show_page(Page::Home);
        return true;
    }
    if (page_ == Page::Choose) {
        if (key == LV_KEY_UP || key == LV_KEY_DOWN) {
            const int next = (species_index(selected_) +
                              (key == LV_KEY_UP ? 2 : 1)) % 3;
            selected_ = static_cast<pet::Species>(next);
            frame_ = 0;
            show_page(Page::Choose);
            return true;
        }
        if (key == 'd' || key == 'c' || key == 'h') {
            selected_ = key == 'd' ? pet::Species::Dog :
                        key == 'c' ? pet::Species::Cat : pet::Species::Hugo;
            frame_ = 0;
            show_page(Page::Choose);
            return true;
        }
        if (key == LV_KEY_ENTER) {
            game_.switch_to(selected_);
            play(game_.current().asleep ? pet::Action::Sleep : pet::Action::Happy);
            play_sound(pet::Action::Happy);
            persist();
            show_page(Page::Home);
            render();
            return true;
        }
        return true;
    }
    if (page_ == Page::Help) {
        if (key == 'v' || key == 'V') {
            game_.sound_enabled = !game_.sound_enabled;
            persist();
            render();
        }
        if ((key == 'i' || key == 'I') && imu_.available()) {
            game_.imu_enabled = !game_.imu_enabled;
            persist();
            render();
        }
        if ((key == 'c' || key == 'C') && mic_.available()) {
            game_.mic_enabled = !game_.mic_enabled;
            mic_.set_enabled(game_.mic_enabled);
            persist();
            render();
        }
        return true;
    }

    if (key <= 127) key = static_cast<uint32_t>(std::tolower(static_cast<unsigned char>(key)));
    if (key == 'm') { selected_ = game_.active; show_page(Page::Choose); return true; }
    if (key == 'h') { show_page(Page::Help); return true; }
    if (key != 'f' && key != 'p' && key != 's') return false;

    const auto now = lv_tick_get();
    if (last_interaction_ != 0 && now - last_interaction_ < 450) return true;
    last_interaction_ = now;
    game_.advance(static_cast<std::int64_t>(std::time(nullptr)));
    if (key == 'f') {
        game_.feed();
        play(pet::Action::Eat);
        play_sound(pet::Action::Eat);
    } else if (key == 'p') {
        if (game_.current().energy < 8) {
            play(pet::Action::Idle, "TOO TIRED");
            play_sound(pet::Action::Happy);
        }
        else { game_.play(); play(pet::Action::Play);
               play_sound(pet::Action::Play); }
    } else {
        game_.toggle_sleep();
        play(game_.current().asleep ? pet::Action::Sleep : pet::Action::Happy,
             game_.current().asleep ? "RESTING" : "AWAKE");
        play_sound(game_.current().asleep ? pet::Action::Sleep : pet::Action::Happy);
    }
    persist();
    render();
    return true;
}

void PetScene::on_timer(lv_timer_t* timer) {
    auto* scene = static_cast<PetScene*>(lv_timer_get_user_data(timer));
    if (scene) scene->tick();
}

void PetScene::tick() {
    const auto now = lv_tick_get();
    const bool clap = mic_.poll(now);
    if (page_ == Page::Home && game_.imu_enabled) {
        const auto motion = imu_.poll(now);
        if (motion != platform::ImuShake::Motion::None) {
            pending_motion_ = motion;
            pending_motion_at_ = now;
        }
    } else {
        pending_motion_ = platform::ImuShake::Motion::None;
    }
    if (page_ == Page::Home && game_.mic_enabled && clap) {
        pending_motion_ = platform::ImuShake::Motion::None;
        game_.current().asleep = false;
        game_.current().mood = pet::clamp_stat(game_.current().mood + 4);
        play(pet::Action::Call, call_status(game_.active));
        play_sound(pet::Action::Call);
        persist();
        render();
    } else if (pending_motion_ != platform::ImuShake::Motion::None &&
               now - pending_motion_at_ >= 350) {
        const auto motion = pending_motion_;
        pending_motion_ = platform::ImuShake::Motion::None;
        game_.current().asleep = false;
        if (motion == platform::ImuShake::Motion::Shake) {
            play(pet::Action::Dizzy, "DIZZY!");
            play_sound(pet::Action::Dizzy);
        } else {
            game_.current().mood = pet::clamp_stat(game_.current().mood + 3);
            play(pet::Action::Happy, "TURN!");
            play_sound(pet::Action::Happy);
        }
        persist();
        render();
    }
    if (now - last_clock_check_ >= 5000) {
        last_clock_check_ = now;
        const auto before = game_.current();
        game_.advance(static_cast<std::int64_t>(std::time(nullptr)));
        if (before.fullness != game_.current().fullness ||
            before.energy != game_.current().energy || before.mood != game_.current().mood) {
            render();
            persist();
        }
    }
    if ((status_override_ ||
         (action_ != pet::Action::Idle && action_ != pet::Action::Sleep)) &&
        lv_tick_elaps(action_start_) >=
            (action_ == pet::Action::Call ? 1500U : 2200U)) {
        play(game_.current().asleep ? pet::Action::Sleep : pet::Action::Idle);
    }
    if (!preview_mode_) ++frame_;
    update_frame();
    if (page_ == Page::Choose) update_choose_preview();
}

} // namespace app
