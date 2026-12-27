#pragma once

class Window;
class RenderManager;
class TickManager;
class StateManager;
class InputManager;

struct EngineContext
{
    Window& window;
    RenderManager& renderer;
    TickManager& tickManager;
    StateManager& stateManager;
    InputManager& inputManager;
};
