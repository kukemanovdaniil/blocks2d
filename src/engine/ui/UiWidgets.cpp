#include "UiWidgets.hpp"

bool Ui::BeginCenteredWindow(const char* id)
{
    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    return ImGui::Begin(id, nullptr, MENU_WINDOW_FLAGS);
}

void Ui::TextCentered(const char* label)
{
    const float windowWidth = ImGui::GetWindowSize().x;
    const float textWidth   = ImGui::CalcTextSize(label).x;

    ImGui::SetCursorPosX((windowWidth - textWidth) * 0.5f);
    ImGui::TextUnformatted(label);
}
