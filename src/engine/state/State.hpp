#pragma once

class RenderManager;
class StateManager;

class State
{
public:
    virtual ~State() = default;
    
    virtual void onEnter() = 0;
    virtual void onExit() = 0;

    virtual void update() = 0;
    virtual void render(RenderManager& renderer) = 0;
    
    void setStateManager(StateManager* manager) noexcept { m_stateManager = manager; }
    
protected:
    StateManager* m_stateManager = nullptr;
};