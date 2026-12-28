#pragma once

#include <imgui.h>
#include "src/engine/state/State.hpp"

class MenuState;

class MenuButtonsState final : public State
{
public:
    explicit MenuButtonsState(MenuState& menu) noexcept : m_menu(menu) {}

    void onEnter() override;
    void onExit() override;

    void update() override;
    void render() override;

private:
    MenuState& m_menu;

    static constexpr ImGuiWindowFlags m_windowFlags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_AlwaysAutoResize |
        ImGuiWindowFlags_NoSavedSettings;
};
