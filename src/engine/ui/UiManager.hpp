#pragma once

struct GLFWwindow;

class UiManager
{
public:
    explicit UiManager(GLFWwindow* window);
    ~UiManager();
    
    UiManager(const UiManager&) = delete;
    UiManager& operator = (const UiManager&) = delete;

    void setVisible(bool visible) noexcept;
    void switchVisible();
    bool isVisible() const noexcept;

    void beginFrame() const;
    void endFrame() const;
private:
    void applyCustomTheme();
    
    bool m_isVisible = true;
};