#pragma once

#include <array>
#include <cstdint>
#include <glm/vec2.hpp>
#include <functional>
#include <string>
#include <unordered_map>

struct GLFWwindow;

enum class Key : uint16_t
{
    Unknown      = 0,
    Space        = 32,
    Apostrophe   = 39,
    Comma        = 44,
    Minus        = 45,
    Period       = 46,
    Slash        = 47,

    Num0 = 48, Num1, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9,

    Semicolon    = 59,
    Equal        = 61,

    A = 65, B, C, D, E, F, G, H, I, J, K, L, M,
    N, O, P, Q, R, S, T, U, V, W, X, Y, Z,

    LeftBracket  = 91,
    Backslash    = 92,
    RightBracket = 93,
    GraveAccent  = 96,

    Escape       = 256,
    Enter        = 257,
    Tab          = 258,
    Backspace    = 259,
    Insert       = 260,
    Delete       = 261,
    Right        = 262,
    Left         = 263,
    Down         = 264,
    Up           = 265,
    PageUp       = 266,
    PageDown     = 267,
    Home         = 268,
    End          = 269,

    F1 = 290, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,

    LeftShift    = 340,
    LeftControl  = 341,
    LeftAlt      = 342,
    RightShift   = 344,
    RightControl = 345,
    RightAlt     = 346
};

enum class MouseButton : uint8_t
{
    Left   = 0,
    Right  = 1,
    Middle = 2,
    Button4 = 3,
    Button5 = 4
};

class InputManager
{
public:
    explicit InputManager(GLFWwindow* window);
    ~InputManager() = default;

    InputManager(const InputManager&) = delete;
    InputManager& operator=(const InputManager&) = delete;

    void update();

    [[nodiscard]] bool isKeyDown(Key key) const noexcept;
    [[nodiscard]] bool isKeyPressed(Key key) const noexcept;
    [[nodiscard]] bool isKeyReleased(Key key) const noexcept;

    [[nodiscard]] bool isMouseButtonDown(MouseButton button) const noexcept;
    [[nodiscard]] bool isMouseButtonPressed(MouseButton button) const noexcept;
    [[nodiscard]] bool isMouseButtonReleased(MouseButton button) const noexcept;

    [[nodiscard]] glm::vec2 getMousePosition() const noexcept { return m_mousePos; }
    [[nodiscard]] glm::vec2 getMouseDelta() const noexcept { return m_mouseDelta; }
    [[nodiscard]] float getScrollDelta() const noexcept { return m_scrollDelta; }

    void bindKeyPressed(Key key, std::function<void()> callback);

    void mapAction(std::string actionName, Key key);
    [[nodiscard]] bool isActionDown(const std::string& actionName) const;
    [[nodiscard]] bool isActionPressed(const std::string& actionName) const;

    void onScroll(double yOffset) noexcept;

private:
    static constexpr size_t MAX_KEYS = 512;
    static constexpr size_t MAX_MOUSE_BUTTONS = 16;

    std::unordered_map<Key, std::vector<std::function<void()>>> m_pressedCallbacks;
    std::unordered_map<std::string, Key> m_actionMap;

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
