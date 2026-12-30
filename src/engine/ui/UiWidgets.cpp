#include "UiWidgets.hpp"
#include <imgui.h>

void Ui::TextCentered(const char* label)
{
    float windowWidth = ImGui::GetWindowSize().x;
    float textWidth   = ImGui::CalcTextSize(label).x;

    ImGui::SetCursorPosX((windowWidth - textWidth) * 0.5f);
    ImGui::TextUnformatted(label);
}
