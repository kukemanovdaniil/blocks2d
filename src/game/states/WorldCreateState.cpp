#include "WorldCreateState.hpp"

#include <cstdio>
#include <filesystem>
#include <memory>
#include <string_view>

#include "src/engine/EngineContext.hpp"
#include "src/engine/filesystem/FileSystem.hpp"
#include "src/engine/state/StateManager.hpp"
#include "src/game/states/GameState.hpp"
#include "src/game/states/MenuState.hpp"
#include "src/game/states/WorldSelectState.hpp"

void WorldCreateState::onEnter()
{
    m_errorMessage.clear();
    const size_t count = FileSystem::getDirectoryCount(FileSystem::getWorldsPath());
    std::snprintf(m_nameBuffer.data(), m_nameBuffer.size(), "World_%zu", count + 1);
}

void WorldCreateState::onExit()
{
}

void WorldCreateState::update()
{
}

void WorldCreateState::render()
{
    auto& stateManager = m_context->stateManager;

    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));

    if (ImGui::Begin("createWorld", nullptr, m_windowFlags))
    {
        ImGui::Text("World Name");
        ImGui::SetNextItemWidth(200.0f);
        if (ImGui::InputText("##worldName", m_nameBuffer.data(), m_nameBuffer.size()))
        {
            m_errorMessage.clear();
        }

        if (!m_errorMessage.empty())
        {
            ImGui::TextColored(ImVec4(0.95f, 0.35f, 0.35f, 1.0f), "%s", m_errorMessage.c_str());
        }

        ImGui::Separator();

        if (ImGui::Button("create", ImVec2(200, 40)))
        {
            const std::string_view worldName(m_nameBuffer.data());

            if (worldName.empty())
            {
                m_errorMessage = "Enter world name";
            }
            else if (worldName.find('/') != std::string_view::npos || worldName.find('\\') != std::string_view::npos)
            {
                m_errorMessage = "Invalid characters";
            }
            else
            {
                std::error_code ec;
                const auto worldPath = FileSystem::getWorldsPath(worldName);

                if (std::filesystem::exists(worldPath, ec))
                {
                    m_errorMessage = "World already exists";
                }
                else if (std::filesystem::create_directories(worldPath, ec) && !ec)
                {
                    stateManager.changeState(std::make_unique<GameState>());
                }
                else
                {
                    m_errorMessage = "Failed to create folder";
                }
            }
        }

        if (ImGui::Button("back", ImVec2(200, 40)))
        {
            m_menu.setSubState(std::make_unique<WorldSelectState>(m_menu));
        }
    }
    ImGui::End();
}
