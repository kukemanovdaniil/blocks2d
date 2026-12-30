#include "WorldCreateState.hpp"

#include <charconv>
#include <cstdio>
#include <functional>
#include <memory>
#include <random>
#include <string_view>
#include <json.hpp>

#include "src/engine/EngineContext.hpp"
#include "src/engine/filesystem/FileSystem.hpp"
#include "src/engine/state/StateManager.hpp"
#include "src/game/states/GameState.hpp"
#include "src/game/states/MenuState.hpp"
#include "src/game/states/WorldSelectState.hpp"
#include "src/game/world/storage/WorldStorage.hpp"
#include "src/engine/ui/UiManager.hpp"

namespace
{
    [[nodiscard]] uint32_t parseOrGenerateSeed(std::string_view seedText)
    {
        if (seedText.empty())
        {
            std::random_device rd;
            return rd();
        }

        uint32_t numericSeed = 0;
        const auto [ptr, ec] = std::from_chars(seedText.data(), seedText.data() + seedText.size(), numericSeed);
        if (ec == std::errc{} && ptr == seedText.data() + seedText.size())
        {
            return numericSeed;
        }

        return static_cast<uint32_t>(std::hash<std::string_view>{}(seedText));
    }
}

void WorldCreateState::onEnter()
{
    m_errorMessage.clear();
    m_seedBuffer.fill('\0');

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
    auto& uiManager = m_context->uiManager;

    if (uiManager.isVisible())
    {
        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    
        if (ImGui::Begin("createWorld", nullptr, m_windowFlags))
        {
            ImGui::SeparatorText("Create World");
            ImGui::Text("Name");
            ImGui::SetNextItemWidth(200.0f);
            if (ImGui::InputText("##worldName", m_nameBuffer.data(), m_nameBuffer.size()))
            {
                m_errorMessage.clear();
            }
    
            ImGui::Spacing();
            ImGui::Text("Seed");
            ImGui::SetNextItemWidth(200.0f);
            ImGui::InputTextWithHint("##worldSeed", "Random", m_seedBuffer.data(), m_seedBuffer.size());
    
            if (!m_errorMessage.empty())
            {
                ImGui::Spacing();
                ImGui::TextColored(ImVec4(0.95f, 0.35f, 0.35f, 1.0f), "%s", m_errorMessage.c_str());
            }
    
            ImGui::Separator();
    
            if (ImGui::Button("Create", ImVec2(200, 40)))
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
                    const uint32_t seed = parseOrGenerateSeed(m_seedBuffer.data());
    
                    if (auto createdWorld = WorldStorage::createWorld(worldName, seed))
                    {
                        stateManager.changeState(std::make_unique<GameState>(std::move(*createdWorld)));
                    }
                    else
                    {
                        m_errorMessage = "World already exists";
                    }
                }
            }
    
            if (ImGui::Button("Back", ImVec2(200, 40)))
            {
                m_menu.setSubState(std::make_unique<WorldSelectState>(m_menu));
            }
        }
        ImGui::End();
    }
}
