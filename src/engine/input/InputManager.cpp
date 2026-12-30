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

    for (const auto& [key, callbacks] : m_pressedCallbacks)
    {
        if (isKeyPressed(key))
        {
            for (const auto& callback : callbacks)
            {
                callback();
            }
        }
    }
}

bool InputManager::isKeyDown(Key key) const noexcept
{
    const auto code = static_cast<size_t>(key);
    return (code < MAX_KEYS) ? m_currentKeys[code] : false;
}

bool InputManager::isKeyPressed(Key key) const noexcept
{
    const auto code = static_cast<size_t>(key);
    return (code < MAX_KEYS) ? (m_currentKeys[code] && !m_previousKeys[code]) : false;
}

bool InputManager::isKeyReleased(Key key) const noexcept
{
    const auto code = static_cast<size_t>(key);
    return (code < MAX_KEYS) ? (!m_currentKeys[code] && m_previousKeys[code]) : false;
}

bool InputManager::isMouseButtonDown(MouseButton button) const noexcept
{
    const auto code = static_cast<size_t>(button);
    return (code < MAX_MOUSE_BUTTONS) ? m_currentMouse[code] : false;
}

bool InputManager::isMouseButtonPressed(MouseButton button) const noexcept
{
    const auto code = static_cast<size_t>(button);
    return (code < MAX_MOUSE_BUTTONS) ? (m_currentMouse[code] && !m_previousMouse[code]) : false;
}

bool InputManager::isMouseButtonReleased(MouseButton button) const noexcept
{
    const auto code = static_cast<size_t>(button);
    return (code < MAX_MOUSE_BUTTONS) ? (!m_currentMouse[code] && m_previousMouse[code]) : false;
}

void InputManager::bindKeyPressed(Key key, std::function<void()> callback)
{
    if (callback)
    {
        m_pressedCallbacks[key].push_back(std::move(callback));
    }
}

void InputManager::mapAction(std::string actionName, Key key)
{
    m_actionMap[std::move(actionName)] = key;
}

bool InputManager::isActionDown(const std::string& actionName) const
{
    const auto it = m_actionMap.find(actionName);
    return (it != m_actionMap.end()) ? isKeyDown(it->second) : false;
}

bool InputManager::isActionPressed(const std::string& actionName) const
{
    const auto it = m_actionMap.find(actionName);
    return (it != m_actionMap.end()) ? isKeyPressed(it->second) : false;
}
