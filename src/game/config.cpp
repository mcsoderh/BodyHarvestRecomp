#include <filesystem>

#include "bodyharvest_config.h"
#include "recompui/config.h"
#include "ultramodern/config.hpp"
#include "util/file.h"

// The HUD is never repositioned, so HUD Placement would only cut the sky off short of the window edges.
static void lock_hud_placement(recomp::config::Config& graphics_config) {
    const auto expand = static_cast<uint32_t>(ultramodern::renderer::HUDRatioMode::Full);
    const std::string& hr_option = recompui::config::graphics::options::hr_option;

    graphics_config.set_option_value(hr_option, expand);
    graphics_config.apply_option_value(hr_option);
    graphics_config.on_json_parse_option(hr_option, [expand](const nlohmann::json&) -> recomp::config::ConfigValueVariant { return expand; });
    graphics_config.update_option_hidden(hr_option, true);
}

void bodyharvest::init_config() {
    std::filesystem::create_directories(recompui::file::get_app_folder_path());

    recompui::config::GeneralTabOptions general_options{};
    general_options.has_rumble_strength = true;
    general_options.has_gyro_sensitivity = false;
    general_options.has_mouse_sensitivity = false;
    recompui::config::create_general_tab(general_options);

    lock_hud_placement(recompui::config::create_graphics_tab());
    recompui::config::create_controls_tab();
    recompui::config::create_sound_tab();

    recompui::config::finalize();
}
