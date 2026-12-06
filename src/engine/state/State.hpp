#pragma once

struct EngineContext;

class State
{
public:
    virtual ~State() = default;

    virtual void onEnter() = 0;
    virtual void onExit() = 0;

    virtual void update() = 0;
    virtual void render() = 0;

    void setContext(EngineContext* context) noexcept { m_context = context; }

protected:
    EngineContext* m_context = nullptr;
};
