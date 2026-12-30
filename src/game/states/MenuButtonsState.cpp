#include "MenuButtonsState.hpp"

#include <memory>
#include "src/engine/EngineContext.hpp"
#include "src/engine/window/Window.hpp"
#include "src/engine/ui/UiManager.hpp"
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

    if (ImGui::Begin("mainMenuButtons", nullptr, m_windowFlags))
    {
        ImGui::SeparatorText("Blocks2D");

        if (ImGui::Button("Worlds", ImVec2(200, 40)))
        {
            m_parent.setSubState(std::make_unique<WorldSelectState>(m_parent));
        }

        if (ImGui::Button("Settings", ImVec2(200, 40)))
        {
            // Передаем действие, которое выполнится при нажатии "Back" в настройках
            m_parent.setSubState(std::make_unique<SettingsState>([&parent = m_parent]() {
                parent.setSubState(std::make_unique<MenuButtonsState>(parent));
            }));
        }

        if (ImGui::Button("Exit", ImVec2(200, 40)))
        {
            window.close();
        }
    }
    ImGui::End();
}
