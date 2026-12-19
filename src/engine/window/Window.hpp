#pragma once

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

    void processInput() const;

    bool isValid();
    [[nodiscard]] GLFWwindow* getNativeWindow() const noexcept;
    
private:
    void createWindow(unsigned int width, unsigned int height, const char* title);
    void deleteWindow();
    static void framebufferSizeCallback(GLFWwindow* window, int width, int height);

    bool m_isInitialized = false;

    GLFWwindow* m_window = nullptr;
};