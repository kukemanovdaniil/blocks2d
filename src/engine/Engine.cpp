#include "Engine.hpp"

#include <glad/glad.h>
#include <memory>
#include <type_traits>
#include "filesystem/FileSystem.hpp"
#include "src/game/states/MenuState.hpp"

Engine::~Engine()
{
}
    
bool Engine::init()
{
    FileSystem::init();
    
    m_window = std::make_unique<Window>(1280, 720, "blocks2d", true);
    if (!m_window->isValid()) { return false; }

    m_uiManager = std::make_unique<UiManager>(m_window->getNativeWindow());

    m_stateManager = std::make_unique<StateManager>();
    m_stateManager->changeState(std::make_unique<MenuState>());
    m_stateManager->applyPendingAction();

    return true;
}
    
void  Engine::run()
{
    while (!m_window->isShouldClose())
    {
        m_window->poolEvents();
        m_window->processInput();

        m_uiManager->beginFrame();
    
        m_stateManager->update();
        m_stateManager->render();

        m_uiManager->endFrame();
    
        m_window->swapBuffers();
        m_stateManager->applyPendingAction();
    }
}
