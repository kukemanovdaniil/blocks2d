#include "MenuState.hpp"

#include "engine/state/StateManager.hpp"
#include "src/engine/EngineContext.hpp"
#include "src/engine/filesystem/FileSystem.hpp"
#include "src/engine/log/Log.hpp"
#include "src/engine/render/RenderManager.hpp"
#include "src/engine/tick/TickManager.hpp"
#include "src/game/states/GameState.hpp"
#include "src/engine/window/Window.hpp"

#include <imgui.h>

void MenuState::onEnter()
{
    Log::print("start MenuState");
}

void MenuState::onExit()
{
}

void MenuState::update()
{
}

void MenuState::render()
{
    auto& renderer = m_context->renderer;
    auto& stateManager = m_context->stateManager;
    auto& window = m_context->window;

    static float bgColor[4] = { 0.05f, 0.05f, 0.05f, 1.0f };
    renderer.clear(bgColor[0], bgColor[1], bgColor[2], bgColor[3]);

    ImGui::SetNextWindowPos(ImVec2(820.0f, 50.0f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(420.0f, 240.0f), ImGuiCond_FirstUseEver);

    if (ImGui::Begin("Blocks2d"))
    {

        if (ImGui::Button("worlds", ImVec2(200, 40))) {
            stateManager.changeState(std::make_unique<GameState>());
        }

        if (ImGui::Button("exit", ImVec2(200, 40))) {
             window.close();
        }
        
    }
    ImGui::End();
}
