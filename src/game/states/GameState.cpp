#include "GameState.hpp"

#include <imgui.h>
#include <memory>

#include "engine/state/StateManager.hpp"
#include "glm/fwd.hpp"
#include "src/engine/EngineContext.hpp"
#include "src/engine/filesystem/FileSystem.hpp"
#include "src/engine/log/Log.hpp"
#include "src/engine/render/RenderManager.hpp"
#include "src/engine/tick/TickManager.hpp"
#include "src/game/states/MenuState.hpp"

void GameState::onEnter()
{
    Log::print("start GameState");

    m_atlasTexture = std::make_unique<Texture>(
        FileSystem::getResPath("textures/blocksAtlas.png"), 
        TextureConfig{
            .minFilter = TextureFilter::Nearest,
            .magFilter = TextureFilter::Nearest,
            .generateMipmaps = true,
            .maxMipmapLevel = 4
        });
    
    for (int y = -20; y < 20; ++y) {
        for (int x = -20; x < 20; ++x) {
            m_worldManager.createChunk({ x, y });
        }
    }


    m_camera.setPosition({ 32.0f, 20.0f });
    m_camera.setZoom(32.0f);
}

void GameState::onExit()
{
    m_atlasTexture.reset();
}

void GameState::update()
{
}

void GameState::render()
{
    auto& renderer = m_context->renderer;

    static float bgColor[4] = { 0.55f, 0.80f, 1.0f, 1.0f };
    static glm::vec2 camPos = { 32.0f, 20.0f };
    static float camZoom = 32.0f;

    renderer.clear(bgColor[0], bgColor[1], bgColor[2], bgColor[3]);

    renderer.beginScene(m_camera);
    if (m_atlasTexture)
    {
        m_chunkRenderer.render(m_worldManager, renderer, *m_atlasTexture);
    }
    renderer.endScene();

    ImGui::SetNextWindowPos(ImVec2(820.0f, 50.0f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(420.0f, 240.0f), ImGuiCond_FirstUseEver);

    if (ImGui::Begin("Engine Stats & Camera"))
    {
        ImGuiIO& io = ImGui::GetIO();
        const unsigned int fps = m_context->tickManager.getFPS();
        ImGui::Text("FPS: %u (%.3f ms/frame)", fps, 1000.0f / (fps > 0 ? static_cast<float>(fps) : 1.0f));
        ImGui::Text("Mouse Pos: (%.0f, %.0f)", io.MousePos.x, io.MousePos.y);

        ImGui::SeparatorText("Camera 2D Controls");
        if (ImGui::DragFloat2("Position (X, Y)", &camPos.x, 0.5f))
        {
            m_camera.setPosition(camPos);
        }
        if (ImGui::DragFloat("Zoom", &camZoom, 0.05f, 0.1f, FLT_MAX))
        {
            m_camera.setZoom(camZoom);
        }
        if (ImGui::Button("Create chunk (on camera center)", ImVec2(-1.0f, 0.0f)))
        {
            glm::vec2 cameraPos = m_camera.getPosition();
            m_worldManager.createChunk(glm::ivec2(cameraPos)/32);
        }
        if (ImGui::Button("Reset Camera", ImVec2(-1.0f, 0.0f)))
        {
            camPos = { 32.0f, 20.0f };
            camZoom = 32.0f;
            m_camera.setPosition(camPos);
            m_camera.setZoom(camZoom);
        }
        if (ImGui::Button("main menu", ImVec2(-1.0f, 0.0f)))
        {
            m_context->stateManager.changeState(std::make_unique<MenuState>());
        }
    }
    ImGui::End();
}
