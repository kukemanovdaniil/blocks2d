#pragma once

#include "src/engine/render/RenderManager.hpp"
#include "src/engine/window/Window.hpp"
#include "src/engine/state/StateManager.hpp"
#include "src/engine/ui/UiManager.hpp"
#include "src/engine/filesystem/FileSystem.hpp"
#include "src/engine/tick/TickManager.hpp"
#include "src/engine/EngineContext.hpp"
#include "src/engine/input/InputManager.hpp"

#include <memory>

class Engine
{
public:
    Engine() = default;
    ~Engine();

    [[nodiscard]] bool init();
    void run();

private:
    std::unique_ptr<Window> m_window;
    std::unique_ptr<RenderManager> m_renderManager;
    std::unique_ptr<TickManager> m_tickManager;
    std::unique_ptr<UiManager> m_uiManager;
    std::unique_ptr<StateManager> m_stateManager;
    std::unique_ptr<InputManager> m_inputManager;
    std::unique_ptr<EngineContext> m_context;
};