#pragma once

#include <functional>
#include <imgui.h>
#include "src/engine/state/State.hpp"

class SettingsState final : public State
{
public:
    explicit SettingsState(std::move_only_function<void()> onBack) noexcept
        : m_onBack(std::move(onBack)) {}

    [[nodiscard]] bool blocksParentUpdate() const noexcept override { return true; }

protected:
    void onRender() override;

private:
    std::move_only_function<void()> m_onBack;

    static constexpr ImGuiWindowFlags m_windowFlags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_AlwaysAutoResize |
        ImGuiWindowFlags_NoSavedSettings;
};
