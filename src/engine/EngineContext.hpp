#pragma once

class Window;
class RenderManager;
class UiManager;
class TickManager;
class StateManager;
class InputManager;

struct EngineContext
{
    Window& window;
    RenderManager& renderer;
    UiManager& uiManager;
    TickManager& tickManager;
    StateManager& stateManager;
    InputManager& inputManager;
};
