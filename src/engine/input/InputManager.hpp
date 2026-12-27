#pragma once

#include <array>
#include <glm/vec2.hpp>

struct GLFWwindow;

class InputManager
{
public:
    explicit InputManager(GLFWwindow* window);
    ~InputManager() = default;

    InputManager(const InputManager&) = delete;
    InputManager& operator=(const InputManager&) = delete;

    void update();

    [[nodiscard]] bool isKeyDown(int key) const noexcept;
    [[nodiscard]] bool isKeyPressed(int key) const noexcept;
    [[nodiscard]] bool isKeyReleased(int key) const noexcept;

    [[nodiscard]] bool isMouseButtonDown(int button) const noexcept;
    [[nodiscard]] bool isMouseButtonPressed(int button) const noexcept;
    [[nodiscard]] bool isMouseButtonReleased(int button) const noexcept;

    [[nodiscard]] glm::vec2 getMousePosition() const noexcept { return m_mousePos; }
    [[nodiscard]] glm::vec2 getMouseDelta() const noexcept { return m_mouseDelta; }
    [[nodiscard]] float getScrollDelta() const noexcept { return m_scrollDelta; }

    void onScroll(double yOffset) noexcept;

private:
    static constexpr int MAX_KEYS = 512;
    static constexpr int MAX_MOUSE_BUTTONS = 16;

    GLFWwindow* m_window = nullptr;

    std::array<bool, MAX_KEYS> m_currentKeys{};
    std::array<bool, MAX_KEYS> m_previousKeys{};

    std::array<bool, MAX_MOUSE_BUTTONS> m_currentMouse{};
    std::array<bool, MAX_MOUSE_BUTTONS> m_previousMouse{};

    glm::vec2 m_mousePos{ 0.0f, 0.0f };
    glm::vec2 m_lastMousePos{ 0.0f, 0.0f };
    glm::vec2 m_mouseDelta{ 0.0f, 0.0f };
    bool m_firstMouse = true;

    float m_scrollAccumulator = 0.0f;
    float m_scrollDelta = 0.0f;
};
