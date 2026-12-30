#pragma once

#include <array>
#include <imgui.h>
#include <string>

#include "src/engine/state/State.hpp"

class WorldCreateState final : public State
{
public:
    explicit WorldCreateState(State& parent) noexcept : m_parent(parent) {}

    void onEnter() override;

protected:
    void onRender() override;

private:
    State& m_parent;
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
