#include "MenuButtonsState.hpp"

#include <memory>
#include "src/engine/EngineContext.hpp"
#include "src/engine/window/Window.hpp"
#include "src/engine/ui/UiManager.hpp"
#include "src/engine/ui/UiWidgets.hpp"
#include "src/game/states/WorldSelectState.hpp"
#include "src/game/states/SettingsState.hpp"

void MenuButtonsState::onRender()
{
    auto& window = m_context->window;
    auto& uiManager = m_context->uiManager;

    if (!uiManager.isVisible())
    {
        return;
    }

    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));

    if (Ui::BeginCenteredWindow("menuButtons"))
    {
        ImGui::SeparatorText("Blocks2D");

        if (ImGui::Button("Worlds", ImVec2(200, 40)))
        {
            m_parent.pushSubState(std::make_unique<WorldSelectState>(m_parent));
        }
        
        if (ImGui::Button("Settings", ImVec2(200, 40)))
        {
            m_parent.pushSubState(std::make_unique<SettingsState>(m_parent));
        }

        if (ImGui::Button("Exit", ImVec2(200, 40)))
        {
            window.close();
        }
    }
    ImGui::End();
}
