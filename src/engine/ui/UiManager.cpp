#include "UiManager.hpp"

#include "src/engine/filesystem/FileSystem.hpp"
#include <string>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

UiManager::~UiManager()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

UiManager::UiManager(GLFWwindow* window)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    static std::string iniPath = FileSystem::getCachePath("imgui.ini").string();
    ImGui::GetIO().IniFilename = iniPath.c_str();
    
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
    
    applyCustomTheme();
}

void UiManager::beginFrame() const
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void UiManager::endFrame() const
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void UiManager::setVisible(bool visible) noexcept
{
    m_isVisible = visible;
}

void UiManager::switchVisible()
{
    setVisible(!m_isVisible);
}

bool UiManager::isVisible() const noexcept
{
    return m_isVisible;
}

void UiManager::applyCustomTheme()
{
    ImGuiStyle& style = ImGui::GetStyle();

    style.WindowRounding    = 6.0f;
    style.ChildRounding     = 4.0f;
    style.FrameRounding     = 4.0f;
    style.PopupRounding     = 4.0f;
    style.ScrollbarRounding = 4.0f;
    style.GrabRounding      = 4.0f;

    style.WindowBorderSize  = 1.0f;
    style.FrameBorderSize   = 1.0f;
    style.PopupBorderSize   = 1.0f;

    style.WindowPadding     = ImVec2(14.0f, 14.0f);
    style.FramePadding      = ImVec2(10.0f, 6.0f);
    style.ItemSpacing       = ImVec2(8.0f, 8.0f);
    style.ItemInnerSpacing  = ImVec2(6.0f, 6.0f);

    style.SeparatorTextAlign      = ImVec2(0.5f, 0.5f);
    style.SeparatorTextBorderSize = 2.0f;
    style.SeparatorTextPadding    = ImVec2(16.0f, 3.0f);

    ImVec4* colors = style.Colors;

    colors[ImGuiCol_Text]                 = ImVec4(0.95f, 0.96f, 0.98f, 1.00f);
    colors[ImGuiCol_TextDisabled]         = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
    colors[ImGuiCol_WindowBg]             = ImVec4(0.11f, 0.12f, 0.14f, 0.92f);
    colors[ImGuiCol_PopupBg]              = ImVec4(0.13f, 0.14f, 0.17f, 0.98f);
    colors[ImGuiCol_Border]               = ImVec4(0.24f, 0.26f, 0.30f, 1.00f);

    colors[ImGuiCol_FrameBg]              = ImVec4(0.17f, 0.19f, 0.22f, 1.00f);
    colors[ImGuiCol_FrameBgHovered]       = ImVec4(0.22f, 0.25f, 0.29f, 1.00f);
    colors[ImGuiCol_FrameBgActive]        = ImVec4(0.26f, 0.30f, 0.35f, 1.00f);

    colors[ImGuiCol_Button]               = ImVec4(0.20f, 0.22f, 0.26f, 1.00f);
    colors[ImGuiCol_ButtonActive]         = ImVec4(0.10f, 0.12f, 0.16f, 1.00f);

    colors[ImGuiCol_TitleBg]              = ImVec4(0.09f, 0.10f, 0.12f, 1.00f);
    colors[ImGuiCol_TitleBgActive]        = ImVec4(0.13f, 0.15f, 0.18f, 1.00f);
    colors[ImGuiCol_Separator]            = ImVec4(0.26f, 0.28f, 0.33f, 1.00f);
    colors[ImGuiCol_CheckMark]            = ImVec4(0.35f, 0.75f, 0.48f, 1.00f);
    colors[ImGuiCol_SliderGrab]           = ImVec4(0.35f, 0.75f, 0.48f, 1.00f);
    colors[ImGuiCol_SliderGrabActive]     = ImVec4(0.42f, 0.85f, 0.56f, 1.00f);
}