#include "Window.hpp"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

Window::Window(unsigned int width, unsigned int height, const char* title, bool vsync)
{
    if (!glfwInit()) 
    {
        return;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    glfwWindowHint(GLFW_DEPTH_BITS, 0);

    createWindow(width, height, title);

    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(vsync ? 1 : 0);
    glfwSetFramebufferSizeCallback(m_window, framebufferSizeCallback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        return;
    }

    m_isInitialized = true;
}

Window::~Window()
{
    deleteWindow();
    glfwTerminate();
}

void Window::createWindow(unsigned int width, unsigned int height, const char* title)
{
    m_window = glfwCreateWindow(width, height, title, nullptr, nullptr);
}

bool Window::isShouldClose() const
{
    return glfwWindowShouldClose(m_window);
}

void Window::poolEvents() const
{
    glfwPollEvents();
}

void Window::swapBuffers() const
{
    glfwSwapBuffers(m_window);
}

void Window::close() noexcept
{
    if (m_window)
    {
        glfwSetWindowShouldClose(m_window, GLFW_TRUE);
    }
}

void Window::setMinimumSize(glm::ivec2 size) noexcept
{
    if (!m_window)
    {
        return;
    }
    
    glfwSetWindowSizeLimits(m_window, size.x, size.y, GLFW_DONT_CARE, GLFW_DONT_CARE);
}

glm::ivec2 Window::getSize() const noexcept
{
    glm::ivec2 size = {0, 0};
    if (m_window)
    {
        glfwGetFramebufferSize(m_window, &size.x, &size.y);
    }
    return size;
}

glm::ivec2 Window::getMonitorSize() const noexcept
{
    
    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    if (!monitor)
    {
        return glm::ivec2{ 1280, 720 };
    }

    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    if (!mode)
    {
        return glm::ivec2{ 1280, 720 };
    }

    return glm::ivec2{ mode->width, mode->height };
}

void Window::framebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void Window::deleteWindow()
{
    glfwDestroyWindow(m_window);
}

void Window::processInput() const
{
    if (glfwGetKey(m_window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(m_window, true);
    }
}
bool Window::isValid()
{
    return m_isInitialized;
}

GLFWwindow* Window::getNativeWindow() const noexcept
{
    return m_window;
}