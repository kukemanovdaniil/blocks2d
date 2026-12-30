#pragma once

#include <memory>

struct EngineContext;

class State
{
public:
    virtual ~State() = default;

    virtual void onEnter() {}
    virtual void onExit() {}

    [[nodiscard]] virtual bool blocksParentUpdate() const noexcept { return false; }

    void update()
    {
        applyPendingSubState();
        onUpdate();

        if (m_subState)
        {
            m_subState->update();
        }
    }

    void render()
    {
        onRender();

        if (m_subState)
        {
            m_subState->render();
        }
    }

    void setSubState(std::unique_ptr<State> nextSubState)
    {
        m_pendingSubState = std::move(nextSubState);
    }

    void clearSubState()
    {
        m_closeSubState = true;
        m_pendingSubState.reset();
    }

    void setContext(EngineContext* context) noexcept { m_context = context; }

protected:
    virtual void onUpdate() {}
    virtual void onRender() {}

    void cleanupSubStates()
    {
        if (m_subState)
        {
            m_subState->onExit();
            m_subState.reset();
        }
        m_pendingSubState.reset();
        m_closeSubState = false;
    }

    EngineContext* m_context = nullptr;

private:
    void applyPendingSubState()
    {
        if (m_closeSubState)
        {
            if (m_subState)
            {
                m_subState->onExit();
                m_subState.reset();
            }
            m_closeSubState = false;
        }

        if (!m_pendingSubState)
        {
            return;
        }

        if (m_subState)
        {
            m_subState->onExit();
        }

        m_subState = std::move(m_pendingSubState);
        m_subState->setContext(m_context);
        m_subState->onEnter();
    }

    std::unique_ptr<State> m_subState;
    std::unique_ptr<State> m_pendingSubState;
    bool m_closeSubState = false;
};
