#pragma once

class Window;
class RenderManager;
class TickManager;
class StateManager;

struct EngineContext
{
    Window& window;
    RenderManager& renderer;
    TickManager& tickManager;
    StateManager& stateManager;
};
