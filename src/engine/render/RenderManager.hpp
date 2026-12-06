#pragma once

#include "src/engine/render/camera/Camera2D.hpp"
#include "src/engine/render/shader/Shader.hpp"
#include <glm/glm.hpp>
#include <memory>

class RenderManager
{
public:
    RenderManager();
    ~RenderManager();

    RenderManager(const RenderManager&) = delete;
    RenderManager& operator=(const RenderManager&) = delete;
    
    void clear(float r, float g, float b, float a = 1.0f) const;
    
    void beginScene(Camera2D& camera) const;
    void endScene() const;

    void drawQuad(const glm::vec2& position, const glm::vec2& size, const glm::vec4& color) const;
    
private:
    std::unique_ptr<Shader> m_quadShader;
    unsigned int m_quadVAO = 0;
    unsigned int m_quadVBO = 0;
    unsigned int m_quadEBO = 0;
};