#include "Engine.hpp"

#include <glad/glad.h>
#include <memory>
#include <glm/vec2.hpp>

#include "engine/config/EngineConfig.hpp"
#include "engine/input/InputManager.hpp"
#include "src/engine/render/RenderManager.hpp"
#include "src/engine/tick/TickManager.hpp"
#include "src/engine/filesystem/FileSystem.hpp"
#include "src/game/states/MenuState.hpp"
#include "src/engine/config/CMakeConfig.hpp"

Engine::~Engine()
{
}
    
bool Engine::init()
{
    FileSystem::init();
    
    m_window = std::make_unique<Window>(EngineConfig::DEFAULT_WINDOW_SIZE.x, EngineConfig::DEFAULT_WINDOW_SIZE.y, EngineConfig::WINDOW_TITLE, true);
    if (!m_window->isValid())
    {
        return false;
    }
    else
    {
        m_window->setMinimumSize(m_window->getMonitorSize()/2);
    }

    m_renderManager = std::make_unique<RenderManager>();

    m_tickManager = std::make_unique<TickManager>();

    m_uiManager = std::make_unique<UiManager>(m_window->getNativeWindow());

    m_stateManager = std::make_unique<StateManager>();

    m_inputManager = std::make_unique<InputManager>(m_window->getNativeWindow());

    m_inputManager->bindKeyPressed(Key::F11, [this]() { m_window->switchFullscreen(); });
    m_inputManager->bindKeyPressed(Key::F1,  [this]() { m_uiManager->switchVisible(); });
    
    m_context = std::make_unique<EngineContext>(EngineContext{ 
        *m_window,
        *m_renderManager,
        *m_uiManager,
        *m_tickManager,
        *m_stateManager,
        *m_inputManager
    });
    m_stateManager->setContext(m_context.get());

    m_stateManager->changeState(std::make_unique<MenuState>());
    m_stateManager->applyPendingAction();

    return true;
}
    
void Engine::run()
{
    while (!m_window->isShouldClose())
    {
        m_window->poolEvents();
        m_window->processInput();

        m_inputManager->update();

        m_tickManager->update();

        while (m_tickManager->shouldTick())
        {
            m_stateManager->update();
        }

        m_uiManager->beginFrame();

        m_stateManager->render();

        m_uiManager->endFrame();
    
        m_window->swapBuffers();
        m_stateManager->applyPendingAction();
    }
}
