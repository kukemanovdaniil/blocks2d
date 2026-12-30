#include "WorldSelectState.hpp"

#include <memory>

#include "imgui.h"
#include "src/game/world/info/WorldInfo.hpp"
#include "src/engine/EngineContext.hpp"
#include "src/engine/filesystem/FileSystem.hpp"
#include "src/engine/state/StateManager.hpp"
#include "src/game/states/GameState.hpp"
#include "src/game/states/MenuButtonsState.hpp"
#include "src/game/states/WorldCreateState.hpp"
#include "src/game/states/MenuState.hpp"
#include "src/game/world/storage/WorldStorage.hpp"
#include "src/engine/ui/UiManager.hpp"

void WorldSelectState::onEnter()
{
    m_worlds = WorldStorage::listAllWorlds();
}

void WorldSelectState::onExit()
{
}

void WorldSelectState::update()
{
}

void WorldSelectState::render()
{
    auto& stateManager = m_context->stateManager;
    auto& uiManager = m_context->uiManager;

    if (uiManager.isVisible())
    {
        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    
        if (ImGui::Begin("worldsList", nullptr, m_windowFlags))
        {
            ImGui::SeparatorText("Worlds");
            
            if (m_worlds.empty())
            {
                ImGui::TextDisabled("No worlds found");
            }
    
            for (size_t i = 0; i < m_worlds.size(); ++i)
            {
                ImGui::PushID(static_cast<int>(i));
                if (ImGui::Button(m_worlds[i].name.c_str(), ImVec2(200, 40)))
                {
                    stateManager.changeState(std::make_unique<GameState>(m_worlds[i]));
                }
                ImGui::PopID();
            }
    
            ImGui::Separator();
            if (ImGui::Button("Create World", ImVec2(200, 40)))
            {
                m_menu.setSubState(std::make_unique<WorldCreateState>(m_menu));
            }
            if (ImGui::Button("Back", ImVec2(200, 40)))
            {
                m_menu.setSubState(std::make_unique<MenuButtonsState>(m_menu));
            }
        }
        ImGui::End(); 
    }
}