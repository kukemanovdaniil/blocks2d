#pragma once

#include <memory>

#include "src/engine/render/camera/Camera2D.hpp"
#include "src/engine/render/texture/Texture.hpp"
#include "src/engine/state/State.hpp"
#include "src/game/world/WorldManager.hpp"
#include "src/game/world/chunk/render/ChunkRenderer.hpp"
#include "src/game/world/info/WorldInfo.hpp"

class GameState final : public State
{
public:
    explicit GameState(WorldInfo worldInfo);

    void onEnter() override;
    void onExit() override;

protected:
    void onUpdate() override;
    void onRender() override;

private:
    Camera2D m_camera;
    WorldManager m_worldManager;
    ChunkRenderer m_chunkRenderer;
    std::unique_ptr<Texture> m_atlasTexture;
    WorldInfo m_worldInfo;

    glm::vec2 m_camPos = { 0.0f, 0.0f };
    float m_camZoom = 0.0f;
};
