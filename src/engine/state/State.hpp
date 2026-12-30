#pragma once

#include <memory>
#include <vector>

struct EngineContext;

class State
{
public:
    virtual ~State() = default;

    virtual void onEnter() {}
    virtual void onExit() {}

    [[nodiscard]] virtual bool blocksParentUpdate() const noexcept { return false; }

    void update();
    void render();

    void pushSubState(std::unique_ptr<State> subState);
    void popSubState();
    void replaceSubState(std::unique_ptr<State> subState);
    void clearSubStates();
    [[nodiscard]] bool hasSubStates() const noexcept { return !m_subStates.empty(); }

    void setContext(EngineContext* context) noexcept { m_context = context; }

protected:
    virtual void onUpdate() {}
    virtual void onRender() {}

    void cleanupSubStates();

    EngineContext* m_context = nullptr;

private:
    enum class PendingAction { None, Push, Pop, Replace, Clear };

    void applyPendingAction();

    std::vector<std::unique_ptr<State>> m_subStates;
    std::unique_ptr<State> m_pendingSubState;
    PendingAction m_pendingAction = PendingAction::None;
};
