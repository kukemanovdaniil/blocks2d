#pragma once

#include <glm/vec2.hpp>

struct GLFWwindow;

class Window
{
public:
    Window(unsigned int width, unsigned int height, const char* title, bool vsync);
    ~Window();
    Window(const Window&) = delete;
    Window& operator = (const Window&) = delete;

    [[nodiscard]] bool isShouldClose() const;
    void poolEvents() const;
    void swapBuffers() const;
    void close() noexcept;

    void setMinimumSize(glm::ivec2 size) noexcept;

    void setFullscreen(bool enabled) noexcept;
    void switchFullscreen() noexcept;
    [[nodiscard]] bool isFullscreen() const noexcept;

    void processInput() const;

    bool isValid();
    [[nodiscard]] GLFWwindow* getNativeWindow() const noexcept;
    [[nodiscard]] glm::ivec2 getMonitorSize() const noexcept;
    [[nodiscard]] glm::ivec2 getSize() const noexcept;
    
private:
    void createWindow(unsigned int width, unsigned int height, const char* title);
    void deleteWindow();
    static void framebufferSizeCallback(GLFWwindow* window, int width, int height);

    bool m_isInitialized = false;

    GLFWwindow* m_window = nullptr;

    bool m_isFullscreen = false;

    glm::ivec2 m_windowedPos{ 100, 100 };
    glm::ivec2 m_windowedSize{ 1280, 720 };
};