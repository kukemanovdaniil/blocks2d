#include "RenderManager.hpp"

#include "src/engine/filesystem/FileSystem.hpp"
#include <cstddef>
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <utility>



RenderMesh::~RenderMesh()
{
    destroy();
}

RenderMesh::RenderMesh(RenderMesh&& other) noexcept
    : m_vao(std::exchange(other.m_vao, 0))
    , m_vbo(std::exchange(other.m_vbo, 0))
    , m_ebo(std::exchange(other.m_ebo, 0))
    , m_indexCount(std::exchange(other.m_indexCount, 0))
{
}

RenderMesh& RenderMesh::operator=(RenderMesh&& other) noexcept
{
    if (this != &other)
    {
        destroy();
        m_vao = std::exchange(other.m_vao, 0);
        m_vbo = std::exchange(other.m_vbo, 0);
        m_ebo = std::exchange(other.m_ebo, 0);
        m_indexCount = std::exchange(other.m_indexCount, 0);
    }
    return *this;
}

void RenderMesh::destroy() noexcept
{
    if (m_vao != 0)
    {
        glDeleteVertexArrays(1, &m_vao);
        m_vao = 0;
    }
    if (m_vbo != 0)
    {
        glDeleteBuffers(1, &m_vbo);
        m_vbo = 0;
    }
    if (m_ebo != 0)
    {
        glDeleteBuffers(1, &m_ebo);
        m_ebo = 0;
    }
    m_indexCount = 0;
}

void RenderMesh::upload(std::span<const Vertex> vertices, std::span<const uint32_t> indices)
{
    m_indexCount = static_cast<unsigned int>(indices.size());
    if (vertices.empty() || indices.empty())
    {
        return;
    }

    if (m_vao == 0)
    {
        glGenVertexArrays(1, &m_vao);
        glGenBuffers(1, &m_vbo);
        glGenBuffers(1, &m_ebo);

        glBindVertexArray(m_vao);

        glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);

        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, pos)));
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, color)));
        glEnableVertexAttribArray(1);

        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, uv)));
        glEnableVertexAttribArray(2);

        glBindVertexArray(0);
    }

    glBindVertexArray(m_vao);

    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(vertices.size_bytes()), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLsizeiptr>(indices.size_bytes()), indices.data(), GL_STATIC_DRAW);

    glBindVertexArray(0);
}






RenderManager::RenderManager()
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    m_quadShader = std::make_unique<Shader>(
        FileSystem::getResPath("shaders/basic.vert"),
        FileSystem::getResPath("shaders/basic.frag")
    );

    m_meshShader = std::make_unique<Shader>(
        FileSystem::getResPath("shaders/mesh.vert"),
        FileSystem::getResPath("shaders/mesh.frag")
    );

    glGenTextures(1, &m_whiteTextureID);
    glBindTexture(GL_TEXTURE_2D, m_whiteTextureID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    constexpr uint32_t whitePixel = 0xFFFFFFFF;
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, &whitePixel);
    glBindTexture(GL_TEXTURE_2D, 0);

    glGenVertexArrays(1, &m_quadVAO);
    glGenBuffers(1, &m_quadVBO);
    glGenBuffers(1, &m_quadEBO);

    glBindVertexArray(m_quadVAO);

    float vertices[] = {
         0.5f,  0.5f, 0.0f,  1.0f, 1.0f,
         0.5f, -0.5f, 0.0f,  1.0f, 0.0f,
        -0.5f, -0.5f, 0.0f,  0.0f, 0.0f,
        -0.5f,  0.5f, 0.0f,  0.0f, 1.0f
    };

    unsigned int indices[] = {
        0, 1, 3,
        1, 2, 3
    };

    glBindBuffer(GL_ARRAY_BUFFER, m_quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_quadEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), reinterpret_cast<void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

RenderManager::~RenderManager()
{
    if (m_whiteTextureID != 0)
    {
        glDeleteTextures(1, &m_whiteTextureID);
    }
    glDeleteVertexArrays(1, &m_quadVAO);
    glDeleteBuffers(1, &m_quadVBO);
    glDeleteBuffers(1, &m_quadEBO);
}

void RenderManager::clear(float r, float g, float b, float a) const
{
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT);
}

void RenderManager::beginScene(Camera2D& camera)
{
    m_activeCamera = &camera;
}

void RenderManager::endScene()
{
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
    if (m_quadShader) m_quadShader->unbind();
    if (m_meshShader) m_meshShader->unbind();
    m_activeCamera = nullptr;
}

void RenderManager::drawQuad(const glm::vec2& position, const glm::vec2& size, const glm::vec4& color)
{
    drawQuadInternal(position, size, m_whiteTextureID, color);
}

void RenderManager::drawQuad(const glm::vec2& position, const glm::vec2& size, const Texture& texture, const glm::vec4& tint)
{
    const unsigned int texID = texture.isValid() ? texture.getID() : m_whiteTextureID;
    drawQuadInternal(position, size, texID, tint);
}

void RenderManager::drawQuadInternal(const glm::vec2& position, const glm::vec2& size, unsigned int textureID, const glm::vec4& color)
{
    if (!m_activeCamera || !m_quadShader || !m_quadShader->isValid())
    {
        return;
    }

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(position, 0.0f));
    model = glm::scale(model, glm::vec3(size, 1.0f));

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureID);

    m_quadShader->bind();
    m_quadShader->setInt("uTexture", 0);
    m_quadShader->setMat4("uViewProj", m_activeCamera->getViewProjectionMatrix());
    m_quadShader->setMat4("uModel", model);
    m_quadShader->setVec4("uColor", color);

    glBindVertexArray(m_quadVAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
}

void RenderManager::drawMesh(const RenderMesh& mesh)
{
    drawMeshInternal(mesh, m_whiteTextureID);
}

void RenderManager::drawMesh(const RenderMesh& mesh, const Texture& texture)
{
    const unsigned int texID = texture.isValid() ? texture.getID() : m_whiteTextureID;
    drawMeshInternal(mesh, texID);
}

void RenderManager::drawMeshInternal(const RenderMesh& mesh, unsigned int textureID)
{
    if (!m_activeCamera || mesh.isEmpty() || !m_meshShader || !m_meshShader->isValid())
    {
        return;
    }

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureID);

    m_meshShader->bind();
    m_meshShader->setInt("uTexture", 0);
    m_meshShader->setMat4("uViewProj", m_activeCamera->getViewProjectionMatrix());

    glBindVertexArray(mesh.getVAO());
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(mesh.getIndexCount()), GL_UNSIGNED_INT, nullptr);
}