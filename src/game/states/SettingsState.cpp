#include "SettingsState.hpp"

#include "imgui.h"
#include "src/engine/EngineContext.hpp"
#include "src/engine/ui/UiManager.hpp"
#include "src/engine/ui/UiWidgets.hpp"

void SettingsState::onRender()
{
    if (!m_context->uiManager.isVisible())
    {
        return;
    }

    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));

    if (ImGui::Begin("settingsWindow", nullptr, m_windowFlags))
    {
        ImGui::SeparatorText("Settings");

        if (ImGui::Button("Credits", ImVec2(200, 40)))
        {
            
        }
        
        Ui::TextCentered("Kukemanov Daniil | MPL-2.0");

        if (ImGui::Button("Back", ImVec2(200, 40)))
        {
            if (m_onBack)
            {
                m_onBack();
            }
        }
    }
    ImGui::End();
}
