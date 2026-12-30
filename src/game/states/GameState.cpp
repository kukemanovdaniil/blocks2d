#include "GameState.hpp"

#include <imgui.h>
#include <memory>

#include "engine/input/InputManager.hpp"
#include "src/engine/EngineContext.hpp"
#include "src/engine/filesystem/FileSystem.hpp"
#include "src/engine/log/Log.hpp"
#include "src/engine/render/RenderManager.hpp"
#include "src/engine/state/StateManager.hpp"
#include "src/engine/tick/TickManager.hpp"
#include "src/engine/ui/UiManager.hpp"
#include "src/game/states/MenuState.hpp"
#include "src/game/world/storage/WorldStorage.hpp"
#include "src/game/states/SettingsState.hpp"

GameState::GameState(WorldInfo worldInfo)
    : m_worldInfo(std::move(worldInfo))
    , m_worldManager(m_worldInfo.seed)
{
}

void GameState::onEnter()
{
    Log::print("start GameState");

    auto& inputManager = m_context->inputManager;

    inputManager.bindKeyPressed(Key::Escape, [this]() {
        if (hasSubStates()) {
            clearSubStates();
        } else {
            pushSubState(std::make_unique<SettingsState>(*this));
        }
    });


    m_atlasTexture = std::make_unique<Texture>(
        FileSystem::getResPath("textures/blocksAtlas.png"),
        TextureConfig{
            .minFilter = TextureFilter::Nearest,
            .magFilter = TextureFilter::Nearest,
            .generateMipmaps = true,
            .maxMipmapLevel = 4
        });

    for (int y = -50; y < 5; ++y)
    {
        for (int x = -15; x < 15; ++x)
        {
            m_worldManager.createChunk({ x, y });
        }
    }

    m_camPos = m_worldInfo.spawnPoint;
    m_camZoom = m_worldInfo.zoom;

    m_camera.setPosition(m_camPos);
    m_camera.setZoom(m_camZoom);
}

void GameState::onExit()
{
    cleanupSubStates();

    m_worldInfo.spawnPoint = m_camera.getPosition();
    m_worldInfo.zoom = m_camera.getZoom();

    WorldStorage::saveWorldInfo(m_worldInfo);

    m_atlasTexture.reset();
}

void GameState::onUpdate()
{
}

void GameState::onRender()
{
    auto& renderer = m_context->renderer;
    auto& uiManager = m_context->uiManager;

    renderer.clear(0.65f, 0.85f, 1.00f, 1.0f);

    renderer.beginScene(m_camera);
    if (m_atlasTexture)
    {
        m_chunkRenderer.render(m_worldManager, renderer, *m_atlasTexture, m_camera);
    }
    renderer.endScene();

    if (!uiManager.isVisible())
    {
        return;
    }

    ImGui::SetNextWindowPos(ImVec2(820.0f, 50.0f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(420.0f, 240.0f), ImGuiCond_FirstUseEver);

    if (ImGui::Begin("Engine Stats & Camera"))
    {
        ImGuiIO& io = ImGui::GetIO();
        const unsigned int fps = m_context->tickManager.getFPS();
        ImGui::Text("FPS: %u (%.3f ms/frame)", fps, 1000.0f / (fps > 0 ? static_cast<float>(fps) : 1.0f));
        ImGui::Text("Mouse Pos: (%.0f, %.0f)", io.MousePos.x, io.MousePos.y);

        ImGui::SeparatorText("Camera 2D Controls");
        if (ImGui::DragFloat2("Position (X, Y)", &m_camPos.x, 0.5f))
        {
            m_camera.setPosition(m_camPos);
        }
        if (ImGui::DragFloat("Zoom", &m_camZoom, 0.05f, 0.1f, FLT_MAX))
        {
            m_camera.setZoom(m_camZoom);
        }
        if (ImGui::Button("Create chunk (on camera center)", ImVec2(-1.0f, 0.0f)))
        {
            const glm::vec2 cameraPos = m_camera.getPosition();
            m_worldManager.createChunk(glm::ivec2(cameraPos) / 32);
        }
        if (ImGui::Button("Reset Camera", ImVec2(-1.0f, 0.0f)))
        {
            m_camPos = { 32.0f, 20.0f };
            m_camZoom = 32.0f;
            m_camera.setPosition(m_camPos);
            m_camera.setZoom(m_camZoom);
        }
        if (ImGui::Button("main menu", ImVec2(-1.0f, 0.0f)))
        {
            m_context->stateManager.changeState(std::make_unique<MenuState>());
        }
    }
    ImGui::End();
}
