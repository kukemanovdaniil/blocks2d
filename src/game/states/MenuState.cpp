#include "MenuState.hpp"

#include "src/engine/log/Log.hpp"

#include <imgui.h>
#include <glad/glad.h>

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
    glClearColor(0.4, 0.8, 0.2, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);

    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    
    ImGui::Begin("Blocks2d");


    ImGui::End();
}