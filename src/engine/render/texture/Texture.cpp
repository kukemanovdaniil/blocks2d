#include "Texture.hpp"

#include <glad/glad.h>
#include <utility>

#define STB_IMAGE_IMPLEMENTATION
#define STBI_WINDOWS_UTF8
#include <stb_image.h>

#include "src/engine/log/Log.hpp"

namespace
{
    GLenum toGLWrap(TextureWrap wrap)
    {
        switch (wrap)
        {
            case TextureWrap::ClampToEdge:    return GL_CLAMP_TO_EDGE;
            case TextureWrap::Repeat:         return GL_REPEAT;
            case TextureWrap::MirroredRepeat: return GL_MIRRORED_REPEAT;
        }
        return GL_CLAMP_TO_EDGE;
    }

    GLenum toGLMagFilter(TextureFilter filter)
    {
        return (filter == TextureFilter::Linear) ? GL_LINEAR : GL_NEAREST;
    }

    GLenum toGLMinFilter(TextureFilter filter, bool useMipmaps)
    {
        if (!useMipmaps)
        {
            return (filter == TextureFilter::Linear) ? GL_LINEAR : GL_NEAREST;
        }
        return (filter == TextureFilter::Linear) ? GL_LINEAR_MIPMAP_LINEAR : GL_NEAREST_MIPMAP_NEAREST;
    }
}

Texture::Texture(const std::filesystem::path& path, const TextureConfig& config)
{
    stbi_set_flip_vertically_on_load(true);

    int channels = 0;
    unsigned char* data = stbi_load(path.string().c_str(), &m_width, &m_height, &channels, 4);
    if (!data)
    {
        Log::print("Failed to load texture:");
        Log::print(path.string());
        return;
    }

    glGenTextures(1, &m_textureID);
    glBindTexture(GL_TEXTURE_2D, m_textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, toGLMinFilter(config.minFilter, config.generateMipmaps));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, toGLMagFilter(config.magFilter));

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, toGLWrap(config.wrapS));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, toGLWrap(config.wrapT));

    if (config.generateMipmaps && config.maxMipmapLevel >= 0)
    {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, 0);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, config.maxMipmapLevel);
    }

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_width, m_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);

    if (config.generateMipmaps)
    {
        glGenerateMipmap(GL_TEXTURE_2D);
    }

    glBindTexture(GL_TEXTURE_2D, 0);
    stbi_image_free(data);
}

Texture::~Texture()
{
    destroy();
}

Texture::Texture(Texture&& other) noexcept
    : m_textureID(std::exchange(other.m_textureID, 0))
    , m_width(std::exchange(other.m_width, 0))
    , m_height(std::exchange(other.m_height, 0))
{
}

Texture& Texture::operator=(Texture&& other) noexcept
{
    if (this != &other)
    {
        destroy();
        m_textureID = std::exchange(other.m_textureID, 0);
        m_width = std::exchange(other.m_width, 0);
        m_height = std::exchange(other.m_height, 0);
    }
    return *this;
}

void Texture::destroy() noexcept
{
    if (m_textureID != 0)
    {
        glDeleteTextures(1, &m_textureID);
        m_textureID = 0;
    }
    m_width = 0;
    m_height = 0;
}

void Texture::bind(unsigned int slot) const noexcept
{
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, m_textureID);
}

void Texture::unbind() const noexcept
{
    glBindTexture(GL_TEXTURE_2D, 0);
}
