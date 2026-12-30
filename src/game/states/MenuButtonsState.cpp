#include "MenuButtonsState.hpp"

#include <ios>
#include <memory>
#include "imgui.h"
#include "src/engine/EngineContext.hpp"
#include "src/engine/window/Window.hpp"
#include "src/game/states/MenuState.hpp"
#include "src/game/states/WorldSelectState.hpp"
#include "src/engine/ui/UiManager.hpp"
#include "src/game/states/SettingsState.hpp"

void MenuButtonsState::onEnter()
{
}

void MenuButtonsState::onExit()
{
}

void MenuButtonsState::update()
{
}

void MenuButtonsState::render()
{
    auto& window = m_context->window;
    auto& uiManager = m_context->uiManager;

    if (uiManager.isVisible())
    {
        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    
        if (ImGui::Begin("mainMenuButtons", nullptr, m_windowFlags))
        {
            ImGui::SeparatorText("Blocks2D");
            if (ImGui::Button("Worlds", ImVec2(200, 40)))
            {
                m_menu.setSubState(std::make_unique<WorldSelectState>(m_menu));
            }

            if (ImGui::Button("Settings", ImVec2(200, 40)))
            {
                m_menu.setSubState(std::make_unique<SettingsState>(m_menu));
            }
    
            if (ImGui::Button("Exit", ImVec2(200, 40)))
            {
                window.close();
            }
        }
        ImGui::End();
    }
}
