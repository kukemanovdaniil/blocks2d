#pragma once

#include "State.hpp"

#include <memory>
#include <vector>

class StateManager 
{
public:
    void pushState(std::unique_ptr<State> state);
    void popState();
    void changeState(std::unique_ptr<State> state);
    void applyPendingAction();

    void update();
    void render();
    [[nodiscard]] bool isEmpty() const noexcept;

    void setContext(EngineContext* context) noexcept { m_context = context; }

private:
    EngineContext* m_context = nullptr;
    enum class PendingAction { None, Push, Pop, Change };
    PendingAction m_pendingAction = PendingAction::None;

	std::unique_ptr<State> m_pendingState = nullptr;

    std::vector<std::unique_ptr<State>> m_states;
};