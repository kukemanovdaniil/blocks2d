#include "RenderManager.hpp"

#include <glad/glad.h>

#include "src/engine/filesystem/FileSystem.hpp"
#include <glm/gtc/matrix_transform.hpp>


RenderManager::~RenderManager()
{
    glDeleteVertexArrays(1, &m_quadVAO);
    glDeleteBuffers(1, &m_quadVBO);
    glDeleteBuffers(1, &m_quadEBO);
}

RenderManager::RenderManager()
{
    m_quadShader = std::make_unique<Shader>(FileSystem::getResPath("shaders/basic.vert"), FileSystem::getResPath("shaders/basic.frag"));

    glGenVertexArrays(1, &m_quadVAO);
    glGenBuffers(1, &m_quadVBO);
    glGenBuffers(1, &m_quadEBO);

    glBindVertexArray(m_quadVAO);

    float vertices[] = {
         0.5f,  0.5f, 0.0f,
         0.5f, -0.5f, 0.0f,
        -0.5f, -0.5f, 0.0f,
        -0.5f,  0.5f, 0.0f
    };
    
    unsigned int indices[] = {
        0, 1, 3,
        1, 2, 3
    };
    
    glBindBuffer(GL_ARRAY_BUFFER, m_quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_quadEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);
    
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void RenderManager::clear(float r, float g, float b, float a) const
{
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT);
}


void RenderManager::beginScene(Camera2D& camera) const
{
    if (!m_quadShader || !m_quadShader->isValid())
    {
        return;
    }

    m_quadShader->bind();
    m_quadShader->setMat4("uViewProj", camera.getViewProjectionMatrix());
    glBindVertexArray(m_quadVAO);
}

void RenderManager::endScene() const
{
    glBindVertexArray(0);
    if (m_quadShader)
    {
        m_quadShader->unbind();
    }
}

void RenderManager::drawQuad(const glm::vec2& position, const glm::vec2& size, const glm::vec4& color) const
{
    if (!m_quadShader || !m_quadShader->isValid())
    {
        return;
    }

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(position, 0.0f));
    model = glm::scale(model, glm::vec3(size, 1.0f));

    m_quadShader->setMat4("uModel", model);
    m_quadShader->setVec4("uColor", color);

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
}
