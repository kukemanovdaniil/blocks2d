#include "SettingsState.hpp"

#include <ios>
#include <memory>

#include "imgui.h"
#include "src/engine/EngineContext.hpp"
#include "src/engine/window/Window.hpp"
#include "src/game/states/MenuState.hpp"
#include "src/engine/ui/UiManager.hpp"
#include "src/game/states/MenuButtonsState.hpp"
#include "src/engine/ui/UiWidgets.hpp"

void SettingsState::onEnter()
{
}

void SettingsState::onExit()
{
}

void SettingsState::update()
{
}

void SettingsState::render()
{
    auto& window = m_context->window;
    auto& uiManager = m_context->uiManager;

    if (uiManager.isVisible())
    {
        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    
        if (ImGui::Begin("settings", nullptr, m_windowFlags))
        {
            ImGui::SeparatorText("Settings");

            Ui::TextCentered("KukemanovDaniil | MPL-2.0");
    
            if (ImGui::Button("Back", ImVec2(200, 40)))
            {
                m_menu.setSubState(std::make_unique<MenuButtonsState>(m_menu));
            }
        }
        ImGui::End();
    }
}
