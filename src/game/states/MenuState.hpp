#pragma once

#include "src/engine/state/State.hpp"
#include "src/engine/render/camera/Camera2D.hpp"

class MenuState final : public State
{
public:
    void onEnter() override;
    void onExit() override;

    void update() override;
    void render(RenderManager& renderer) override;

private:
    Camera2D m_camera;
};