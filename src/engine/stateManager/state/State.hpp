#pragma once

class StateManager;

class State
{
public:
    virtual ~State() = default;
    
    virtual void onEnter() = 0;
    virtual void onExit() = 0;

    virtual void update() = 0;
    virtual void render() = 0;

    void setStateManager(StateManager* manager) noexcept { m_stateManager = manager; }
    protected: StateManager* m_stateManager = nullptr;
};