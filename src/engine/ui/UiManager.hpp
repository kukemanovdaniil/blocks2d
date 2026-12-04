#pragma once

struct GLFWwindow;

class UiManager
{
public:
    explicit UiManager(GLFWwindow* window);
    ~UiManager();
    
    UiManager(const UiManager&) = delete;
    UiManager& operator = (const UiManager&) = delete;

    void beginFrame() const;
    void endFrame() const;
};