#pragma once

#include <filesystem>

class Texture
{
public:
    explicit Texture(const std::filesystem::path& path);
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    Texture(Texture&& other) noexcept;
    Texture& operator=(Texture&& other) noexcept;

    void bind(unsigned int slot = 0) const noexcept;
    void unbind() const noexcept;

    [[nodiscard]] bool isValid() const noexcept { return m_textureID != 0; }
    [[nodiscard]] unsigned int getID() const noexcept { return m_textureID; }
    [[nodiscard]] int getWidth() const noexcept { return m_width; }
    [[nodiscard]] int getHeight() const noexcept { return m_height; }

private:
    void destroy() noexcept;

    unsigned int m_textureID = 0;
    int m_width = 0;
    int m_height = 0;
};
