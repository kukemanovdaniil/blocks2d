#include "MenuState.hpp"

#include "src/engine/EngineContext.hpp"
#include "src/engine/log/Log.hpp"
#include "src/engine/render/RenderManager.hpp"
#include "src/game/states/MenuButtonsState.hpp"

void MenuState::onEnter()
{
    Log::print("start MenuState");
    setSubState(std::make_unique<MenuButtonsState>(*this));
    applyPendingSubState();
}

void MenuState::onExit()
{
    if (m_subState)
    {
        m_subState->onExit();
        m_subState.reset();
    }
    m_pendingSubState.reset();
}

void MenuState::setSubState(std::unique_ptr<State> nextSubState)
{
    m_pendingSubState = std::move(nextSubState);
}

void MenuState::applyPendingSubState()
{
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

void MenuState::update()
{
    applyPendingSubState();

    if (m_subState)
    {
        m_subState->update();
    }
}

void MenuState::render()
{
    m_context->renderer.clear(bgColor[0], bgColor[1], bgColor[2], bgColor[3]);

    if (m_subState)
    {
        m_subState->render();
    }
}
