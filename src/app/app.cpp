#include "app.h"

#include "asset_manager.h"
#include "linux_input.h"
#include "logger.h"
#include "pet_scene.h"
#include "screenshot_service.h"

#include "lvgl.h"

#include <cstdint>

#if USE_DESKTOP
#include "desktop_simulator_frame.h"
#else
#if APP_USE_DRM
#include "src/drivers/display/drm/lv_linux_drm.h"
#else
#include "src/drivers/display/fb/lv_linux_fbdev.h"
#endif
#endif

#ifndef APP_FRAMEBUFFER_DEVICE
#define APP_FRAMEBUFFER_DEVICE "/dev/fb0"
#endif
#ifndef APP_DRM_DEVICE
#define APP_DRM_DEVICE "/dev/dri/card0"
#endif
#ifndef APP_DRM_CONNECTOR_ID
#define APP_DRM_CONNECTOR_ID -1
#endif

namespace app {
namespace {

#if !USE_DESKTOP
lv_display_t* init_device_display() {
#if APP_USE_DRM
    auto* display = lv_linux_drm_create();
    if (!display) return nullptr;
    if (lv_linux_drm_set_file(display, APP_DRM_DEVICE, APP_DRM_CONNECTOR_ID) != LV_RESULT_OK) {
        lv_display_delete(display);
        return nullptr;
    }
#else
    auto* display = lv_linux_fbdev_create();
    if (!display) return nullptr;
    if (lv_linux_fbdev_set_file(display, APP_FRAMEBUFFER_DEVICE) != LV_RESULT_OK) {
        lv_display_delete(display);
        return nullptr;
    }
#endif
    platform::init_key_input(display);
    return display;
}
#endif

} // namespace

int Application::run(const std::string& capture_path, bool capture_cat,
                     bool capture_choose, bool capture_help,
                     const std::string& reaction, bool capture_hugo) {
    logger::Logger::init();
    logger::Logger::set_tag("cardpet");
    lv_init();
    AssetManager assets;

#if USE_DESKTOP
    DesktopSimulatorFrame simulator(assets);
    auto* display = simulator.display();
#else
    auto* display = init_device_display();
#endif
    if (!display) {
        LOG_ERROR("display initialization failed");
        return 1;
    }

    auto* font = assets.load_standard_font(12, StandardFontWeight::Regular);
    if (font) {
        auto* theme = lv_theme_default_init(display, lv_color_hex(0xf6be76),
                                            lv_color_hex(0x91c9bb), true, font);
        lv_display_set_theme(display, theme);
    }

    bool running = true;
    const auto capture_started = lv_tick_get();
    {
        PetScene scene(assets, running, !capture_path.empty());
        if (capture_cat) scene.preview_cat();
        if (capture_hugo) scene.preview_hugo();
        if (capture_choose) scene.preview_choose(capture_hugo ? pet::Species::Hugo :
                                                pet::Species::Dog);
        if (capture_help) scene.preview_help();
        if (reaction == "dog-call") scene.preview_reaction(pet::Species::Dog, pet::Action::Call);
        if (reaction == "cat-call") scene.preview_reaction(pet::Species::Cat, pet::Action::Call);
        if (reaction == "dog-dizzy") scene.preview_reaction(pet::Species::Dog, pet::Action::Dizzy);
        if (reaction == "cat-dizzy") scene.preview_reaction(pet::Species::Cat, pet::Action::Dizzy);
        if (reaction == "hugo-idle") scene.preview_reaction(pet::Species::Hugo, pet::Action::Idle);
        if (reaction == "hugo-happy") scene.preview_reaction(pet::Species::Hugo, pet::Action::Happy);
        if (reaction == "hugo-eat") scene.preview_reaction(pet::Species::Hugo, pet::Action::Eat);
        if (reaction == "hugo-play") scene.preview_reaction(pet::Species::Hugo, pet::Action::Play);
        if (reaction == "hugo-sleep") scene.preview_reaction(pet::Species::Hugo, pet::Action::Sleep);
        if (reaction == "hugo-call") scene.preview_reaction(pet::Species::Hugo, pet::Action::Call);
        if (reaction == "hugo-dizzy") scene.preview_reaction(pet::Species::Hugo, pet::Action::Dizzy);
        lv_screen_load(scene.root());
        while (running
#if USE_DESKTOP
               && simulator.process_events()
#endif
        ) {
            lv_timer_handler();
            if (!capture_path.empty() && lv_tick_elaps(capture_started) >= 800) {
                const auto result = platform::screenshot::capture_active_screen_to(capture_path);
                if (!result.success) {
                    LOG_ERROR("screenshot failed: {}", result.error);
                    return 2;
                }
                LOG_INFO("screenshot saved: {}", result.path);
                break;
            }
            lv_delay_ms(5);
        }
    }
    return 0;
}

} // namespace app
