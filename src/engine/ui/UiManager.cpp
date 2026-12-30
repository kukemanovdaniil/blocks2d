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