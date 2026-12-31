#include "SettingsState.hpp"

#include <memory>
#include "imgui.h"
#include "src/engine/EngineContext.hpp"
#include "src/engine/ui/UiManager.hpp"
#include "src/engine/ui/UiWidgets.hpp"
#include "src/game/states/CreditsState.hpp"

void SettingsState::onRender()
{
    if (!m_context->uiManager.isVisible())
    {
        return;
    }

    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));

    if (Ui::BeginCenteredWindow("settingsWindow"))
    {
        ImGui::SeparatorText("Settings");

        if (ImGui::Button("Credits", ImVec2(200, 40)))
        {
            m_parent.pushSubState(std::make_unique<CreditsState>(m_parent));
        }

        ImGui::Separator();

        if (ImGui::Button("Back", ImVec2(200, 40)))
        {
            m_parent.popSubState();
        }
    }
    ImGui::End();
}
