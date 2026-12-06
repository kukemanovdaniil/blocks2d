#include "MenuState.hpp"

#include "engine/tick/TickManager.hpp"
#include "src/engine/log/Log.hpp"
#include "src/engine/render/RenderManager.hpp"
#include "src/engine/EngineContext.hpp"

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
    auto& renderer = m_context->renderer;
    
    static float bgColor[4] = { 0.15f, 0.18f, 0.22f, 1.0f };
    static glm::vec2 camPos = { 0.0f, 0.0f };
    static float camZoom = 1.0f;
    
    renderer.clear(bgColor[0], bgColor[1], bgColor[2], bgColor[3]);
    
    renderer.beginScene(m_camera);
    
    const int cols = 100;
    const int rows = 100;
    
    const float blockSize = 1.0f;
    const float gap = 0.0f;
    const float step = blockSize + gap;
    
    const float startX = -((cols - 1) * step) * 0.5f;
    const float startY = -((rows - 1) * step) * 0.5f;
    
    for (int y = 0; y < rows; ++y)
    {
        for (int x = 0; x < cols; ++x)
        {
            const glm::vec2 pos = { startX + x * step, startY + y * step };
            const glm::vec2 size = { blockSize, blockSize };
    
            const glm::vec4 color = {
                static_cast<float>(x) / cols,
                static_cast<float>(y) / rows,
                0.5f,
                1.0f
            };
    
            renderer.drawQuad(pos, size, color);
        }
    }
    
    renderer.endScene();
    
    ImGui::SetNextWindowPos(ImVec2(820.0f, 50.0f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(420.0f, 440.0f), ImGuiCond_FirstUseEver);
    
    if (ImGui::Begin("Engine Stats & Camera"))
    {
        ImGuiIO& io = ImGui::GetIO();
        const unsigned int fps = m_context->tickManager.getFPS();
        ImGui::Text("FPS: %u (%.3f ms/frame)", fps, 1000.0f / (fps > 0 ? static_cast<float>(fps) : 1.0f));
        ImGui::Text("Mouse Pos: (%.0f, %.0f)", io.MousePos.x, io.MousePos.y);
    
        ImGui::SeparatorText("Camera 2D Controls");
        if (ImGui::DragFloat2("Position (X, Y)", &camPos.x, 0.25f))
        {
            m_camera.setPosition(camPos);
        }
        if (ImGui::DragFloat("Zoom", &camZoom, 0.01f, 0.1f, 256.0f))
        {
            m_camera.setZoom(camZoom);
        }
        if (ImGui::Button("Reset Camera", ImVec2(-1.0f, 0.0f)))
        {
            camPos = { 0.0f, 0.0f };
            camZoom = 1.0f;
            m_camera.setPosition(camPos);
            m_camera.setZoom(camZoom);
        }
    }
    ImGui::End();
}