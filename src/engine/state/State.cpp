#include "State.hpp"

void State::update()
{
    applyPendingAction();

    const bool parentBlocked = !m_subStates.empty() && m_subStates.back()->blocksParentUpdate();
    if (!parentBlocked)
    {
        onUpdate();
    }

    if (!m_subStates.empty())
    {
        m_subStates.back()->update();
    }
}

void State::render()
{
    onRender();

    if (!m_subStates.empty())
    {
        m_subStates.back()->render();
    }
}

void State::pushSubState(std::unique_ptr<State> subState)
{
    m_pendingSubState = std::move(subState);
    m_pendingAction = PendingAction::Push;
}

void State::popSubState()
{
    m_pendingSubState.reset();
    m_pendingAction = PendingAction::Pop;
}

void State::replaceSubState(std::unique_ptr<State> subState)
{
    m_pendingSubState = std::move(subState);
    m_pendingAction = PendingAction::Replace;
}

void State::clearSubStates()
{
    m_pendingSubState.reset();
    m_pendingAction = PendingAction::Clear;
}

void State::cleanupSubStates()
{
    while (!m_subStates.empty())
    {
        m_subStates.back()->onExit();
        m_subStates.pop_back();
    }
    m_pendingSubState.reset();
    m_pendingAction = PendingAction::None;
}

void State::applyPendingAction()
{
    switch (m_pendingAction)
    {
        case PendingAction::Push:
            if (m_pendingSubState)
            {
                m_pendingSubState->setContext(m_context);
                m_pendingSubState->onEnter();
                m_subStates.push_back(std::move(m_pendingSubState));
            }
            break;

        case PendingAction::Pop:
            if (!m_subStates.empty())
            {
                m_subStates.back()->onExit();
                m_subStates.pop_back();
            }
            break;

        case PendingAction::Replace:
            if (!m_subStates.empty())
            {
                m_subStates.back()->onExit();
                m_subStates.pop_back();
            }
            if (m_pendingSubState)
            {
                m_pendingSubState->setContext(m_context);
                m_pendingSubState->onEnter();
                m_subStates.push_back(std::move(m_pendingSubState));
            }
            break;

        case PendingAction::Clear:
            cleanupSubStates();
            break;

        case PendingAction::None:
            break;
    }

    m_pendingAction = PendingAction::None;
}
