#include "InputManager.hpp"

#include <GLFW/glfw3.h>

namespace
{
    void scrollCallback(GLFWwindow* window, double /*xOffset*/, double yOffset)
    {
        if (auto* input = static_cast<InputManager*>(glfwGetWindowUserPointer(window)))
        {
            input->onScroll(yOffset);
        }
    }
}

InputManager::InputManager(GLFWwindow* window)
    : m_window(window)
{
    if (m_window)
    {
        glfwSetWindowUserPointer(m_window, this);
        glfwSetScrollCallback(m_window, scrollCallback);
    }
}

void InputManager::onScroll(double yOffset) noexcept
{
    m_scrollAccumulator += static_cast<float>(yOffset);
}

void InputManager::update()
{
    if (!m_window)
    {
        return;
    }

    m_previousKeys = m_currentKeys;
    for (int key = 0; key < MAX_KEYS; ++key)
    {
        m_currentKeys[key] = (glfwGetKey(m_window, key) == GLFW_PRESS);
    }

    m_previousMouse = m_currentMouse;
    for (int button = 0; button < MAX_MOUSE_BUTTONS; ++button)
    {
        m_currentMouse[button] = (glfwGetMouseButton(m_window, button) == GLFW_PRESS);
    }

    double mouseX = 0.0;
    double mouseY = 0.0;
    glfwGetCursorPos(m_window, &mouseX, &mouseY);

    m_mousePos = { static_cast<float>(mouseX), static_cast<float>(mouseY) };
    if (m_firstMouse)
    {
        m_lastMousePos = m_mousePos;
        m_firstMouse = false;
    }
    m_mouseDelta = m_mousePos - m_lastMousePos;
    m_lastMousePos = m_mousePos;

    m_scrollDelta = m_scrollAccumulator;
    m_scrollAccumulator = 0.0f;
}

bool InputManager::isKeyDown(int key) const noexcept
{
    return (key >= 0 && key < MAX_KEYS) ? m_currentKeys[key] : false;
}

bool InputManager::isKeyPressed(int key) const noexcept
{
    return (key >= 0 && key < MAX_KEYS) ? (m_currentKeys[key] && !m_previousKeys[key]) : false;
}

bool InputManager::isKeyReleased(int key) const noexcept
{
    return (key >= 0 && key < MAX_KEYS) ? (!m_currentKeys[key] && m_previousKeys[key]) : false;
}

bool InputManager::isMouseButtonDown(int button) const noexcept
{
    return (button >= 0 && button < MAX_MOUSE_BUTTONS) ? m_currentMouse[button] : false;
}

bool InputManager::isMouseButtonPressed(int button) const noexcept
{
    return (button >= 0 && button < MAX_MOUSE_BUTTONS) ? (m_currentMouse[button] && !m_previousMouse[button]) : false;
}

bool InputManager::isMouseButtonReleased(int button) const noexcept
{
    return (button >= 0 && button < MAX_MOUSE_BUTTONS) ? (!m_currentMouse[button] && m_previousMouse[button]) : false;
}
