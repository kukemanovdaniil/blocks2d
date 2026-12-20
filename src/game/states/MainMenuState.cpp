#include "MainMenuState.hpp"

#include <memory>
#include "src/engine/EngineContext.hpp"
#include "src/engine/window/Window.hpp"
#include "src/game/states/MenuState.hpp"
#include "src/game/states/WorldSelectState.hpp"

void MainMenuState::onEnter()
{
}

void MainMenuState::onExit()
{
}

void MainMenuState::update()
{
}

void MainMenuState::render()
{
    auto& window = m_context->window;

    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));

    if (ImGui::Begin("mainMenuButtons", nullptr, m_windowFlags))
    {
        if (ImGui::Button("worlds", ImVec2(200, 40)))
        {
            m_menu.setSubState(std::make_unique<WorldSelectState>(m_menu));
        }

        if (ImGui::Button("exit", ImVec2(200, 40)))
        {
            window.close();
        }
    }
    ImGui::End();
}
