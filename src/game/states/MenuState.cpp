#include "MenuState.hpp"

#include "src/engine/EngineContext.hpp"
#include "src/engine/log/Log.hpp"
#include "src/engine/render/RenderManager.hpp"
#include "src/game/states/MenuButtonsState.hpp"

void MenuState::onEnter()
{
    Log::print("start MenuState");
    pushSubState(std::make_unique<MenuButtonsState>(*this));
}

void MenuState::onExit()
{
    cleanupSubStates();
}

void MenuState::onRender()
{
    m_context->renderer.clear(bgColor[0], bgColor[1], bgColor[2], bgColor[3]);
}
