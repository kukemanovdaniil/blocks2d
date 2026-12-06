#include "StateManager.hpp"

void StateManager::pushState(std::unique_ptr<State> state)
{
    m_pendingAction = PendingAction::Push;
    m_pendingState = std::move(state);
}

void StateManager::popState()
{
    m_pendingAction = PendingAction::Pop;
}

void StateManager::changeState(std::unique_ptr<State> state)
{
    m_pendingAction = PendingAction::Change;
    m_pendingState = std::move(state);
}

void StateManager::applyPendingAction()
{
    switch (m_pendingAction)
    {
        case PendingAction::Push:
            if (m_pendingState)
            {
                m_pendingState->setStateManager(this);
                m_pendingState->onEnter();
                m_states.push_back(std::move(m_pendingState));
            }
            break;

        case PendingAction::Pop:
            if (!m_states.empty())
            {
                m_states.back()->onExit();
                m_states.pop_back();
            }
            break;

        case PendingAction::Change:
            while (!m_states.empty())
            {
                m_states.back()->onExit();
                m_states.pop_back();
            }
            if (m_pendingState)
            {
                m_pendingState->setStateManager(this);
                m_pendingState->onEnter();
                m_states.push_back(std::move(m_pendingState));
            }
            break;

        case PendingAction::None:
            break;
    }

    m_pendingAction = PendingAction::None;
}

void StateManager::update()
{
    if (!m_states.empty())
    {
        m_states.back()->update();
    }
}

void StateManager::render(RenderManager& renderer)
{
    for (const auto& state : m_states)
    {
        state->render(renderer);
    }
}

bool StateManager::isEmpty() const noexcept
{
    return m_states.empty();
}
