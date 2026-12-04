#pragma once

#include "src/engine/window/Window.hpp"
#include "src/engine/stateManager/StateManager.hpp"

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
    std::unique_ptr<StateManager> m_stateManager;
};