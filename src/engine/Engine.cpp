#include "Engine.hpp"

#include <glad/glad.h>

Engine::~Engine()
{
}
    
bool Engine::init()
{
    m_window = std::make_unique<Window>(1280, 720, "blocks2d", true);
    
    return m_window->isValid();
}
    
void  Engine::run()
{
    while (!m_window->isShouldClose())
    {
        m_window->processInput();

        glClearColor(0.5, 0.2, 0.9, 1.0);
        glClear(GL_COLOR_BUFFER_BIT);

        m_window->swapBuffers();
        m_window->poolEvents();
    }
}
