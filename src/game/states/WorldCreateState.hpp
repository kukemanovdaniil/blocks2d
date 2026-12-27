#pragma once

#include <array>
#include <imgui.h>
#include <string>

#include "src/engine/state/State.hpp"

class MenuState;

class WorldCreateState final : public State
{
public:
    explicit WorldCreateState(MenuState& menu) noexcept : m_menu(menu) {}

    void onEnter() override;
    void onExit() override;

    void update() override;
    void render() override;

private:
    MenuState& m_menu;
    std::array<char, 32> m_seedBuffer{};
    std::array<char, 64> m_nameBuffer{};
    std::string m_errorMessage;

    static constexpr ImGuiWindowFlags m_windowFlags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_AlwaysAutoResize |
        ImGuiWindowFlags_NoSavedSettings;
};
