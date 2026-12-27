#pragma once

#include "src/engine/render/camera/Camera2D.hpp"
#include "src/engine/render/shader/Shader.hpp"
#include "src/engine/render/texture/Texture.hpp"
#include <cstdint>
#include <glm/glm.hpp>
#include <memory>
#include <span>

struct Vertex
{
    glm::vec2 pos;
    glm::vec4 color;
    glm::vec2 uv;
};

class RenderMesh
{
public:
    RenderMesh() = default;
    ~RenderMesh();

    RenderMesh(const RenderMesh&) = delete;
    RenderMesh& operator=(const RenderMesh&) = delete;

    RenderMesh(RenderMesh&& other) noexcept;
    RenderMesh& operator=(RenderMesh&& other) noexcept;

    void upload(std::span<const Vertex> vertices, std::span<const uint32_t> indices);

    [[nodiscard]] unsigned int getVAO() const noexcept { return m_vao; }
    [[nodiscard]] unsigned int getIndexCount() const noexcept { return m_indexCount; }
    [[nodiscard]] bool isEmpty() const noexcept { return m_indexCount == 0; }

private:
    void destroy() noexcept;

    unsigned int m_vao = 0;
    unsigned int m_vbo = 0;
    unsigned int m_ebo = 0;
    unsigned int m_indexCount = 0;
};

class RenderManager
{
public:
    RenderManager();
    ~RenderManager();

    RenderManager(const RenderManager&) = delete;
    RenderManager& operator=(const RenderManager&) = delete;
    
    void clear(float r, float g, float b, float a = 1.0f) const;
    
    void beginScene(Camera2D& camera);
    void endScene();

    void drawQuad(const glm::vec2& position, const glm::vec2& size, const glm::vec4& color);
    
    void drawQuad(const glm::vec2& position, const glm::vec2& size, const Texture& texture, const glm::vec4& tint = { 1.0f, 1.0f, 1.0f, 1.0f });
    void drawGradientQuad(const glm::vec2& position, const glm::vec2& size, const glm::vec4& topColor, const glm::vec4& bottomColor);


    void drawMesh(const RenderMesh& mesh);
    void drawMesh(const RenderMesh& mesh, const Texture& texture);
    
private:
    void drawQuadInternal(const glm::vec2& position, const glm::vec2& size, unsigned int textureID, const glm::vec4& color);
    void drawMeshInternal(const RenderMesh& mesh, unsigned int textureID);

    Camera2D* m_activeCamera = nullptr;

    std::unique_ptr<Shader> m_quadShader;
    unsigned int m_quadVAO = 0;
    unsigned int m_quadVBO = 0;
    unsigned int m_quadEBO = 0;

    std::unique_ptr<Shader> m_meshShader;
    unsigned int m_whiteTextureID = 0;
};
