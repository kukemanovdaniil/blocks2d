#include "CreditsState.hpp"

#include "imgui.h"
#include "src/engine/EngineContext.hpp"
#include "src/engine/ui/UiManager.hpp"
#include "src/engine/ui/UiWidgets.hpp"
#include "src/engine/EngineConfig.hpp"

void CreditsState::onRender()
{
    if (!m_context->uiManager.isVisible())
    {
        return;
    }

    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));

    if (Ui::BeginCenteredWindow("credits"))
    {
        ImGui::SeparatorText("Credits");

        Ui::TextCentered(EngineConfig::CMake::TITLE);
        Ui::TextCentered("{} {}", EngineConfig::CMake::VERSION, EngineConfig::CMake::STAGE);

        ImGui::Spacing();
        ImGui::SeparatorText("Art & Textures");
        Ui::TextCentered("Kukemanov Daniil");
        Ui::TextCentered("Httpsrosetka");
        
        ImGui::Spacing();
        ImGui::SeparatorText("Powered by");
        Ui::TextCentered("C++23 | OpenGL 3.3 | CMake");
        Ui::TextCentered("GLFW | GLAD | GLM | Dear ImGui");
        Ui::TextCentered("FastNoiseLite | stb_image");
        Ui::TextCentered("nlohmann/json");

        ImGui::Spacing();
        ImGui::SeparatorText("Special Thanks");
        Ui::TextCentered("You <3");

        ImGui::Spacing();

        Ui::TextCentered("Kukemanov Daniil | MPL-2.0");

        ImGui::Separator();

        if (ImGui::Button("Back", ImVec2(-1.0f, 40)))
        {
            m_parent.popSubState();
        }
    }
    ImGui::End();
}
