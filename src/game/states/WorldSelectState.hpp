#pragma once

#include <imgui.h>
#include <string>
#include <vector>

#include "src/engine/state/State.hpp"
#include "src/game/world/info/WorldInfo.hpp"

class MenuState;

class WorldSelectState final : public State
{
public:
    explicit WorldSelectState(MenuState& menu) noexcept : m_menu(menu) {}

    void onEnter() override;
    void onExit() override;

    void update() override;
    void render() override;

private:
    MenuState& m_menu;
    std::vector<WorldInfo> m_worlds;

    static constexpr ImGuiWindowFlags m_windowFlags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_AlwaysAutoResize |
        ImGuiWindowFlags_NoSavedSettings;
};
