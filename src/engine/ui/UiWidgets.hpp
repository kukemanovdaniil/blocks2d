#pragma once

#include <imgui.h>
#include <format>
#include <string>
#include <utility>

namespace Ui {

    inline constexpr ImGuiWindowFlags MENU_WINDOW_FLAGS =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_AlwaysAutoResize |
        ImGuiWindowFlags_NoSavedSettings;

    bool BeginCenteredWindow(const char* id);

    void TextCentered(const char* label);

    template <typename... Args>
    void TextCentered(std::format_string<Args...> fmt, Args&&... args) {
        const std::string formatted = std::format(fmt, std::forward<Args>(args)...);
        TextCentered(formatted.c_str());
    }
}
