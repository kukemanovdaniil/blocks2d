#include "Camera2D.hpp"

#include <glad/glad.h>
#include <algorithm>
#include <glm/gtc/matrix_transform.hpp>

void Camera2D::setPosition(const glm::vec2& position)
{
    m_position = position;
    m_dirty = true;
}

void Camera2D::move(const glm::vec2& offset)
{
    m_position += offset;
    m_dirty = true;
}

void Camera2D::setZoom(float zoom)
{
    m_zoom = std::max(zoom, 0.1f);
    m_dirty = true;
}

const glm::mat4& Camera2D::getViewProjectionMatrix()
{
    int viewport[4] = { 0, 0, 0, 0 };
    glGetIntegerv(GL_VIEWPORT, viewport);

    const float width = static_cast<float>(viewport[2]);
    const float height = static_cast<float>(viewport[3]);

    if (width > 0.0f && height > 0.0f && (m_dirty || width != m_lastWidth || height != m_lastHeight))
    {
        recalculateMatrices(width, height);
    }

    return m_viewProjectionMatrix;
}

const AABB& Camera2D::getVisibleAABB()
{
    getViewProjectionMatrix();
    return m_visibleAABB;
}

void Camera2D::recalculateMatrices(float width, float height)
{
    m_lastWidth = width;
    m_lastHeight = height;

    const float halfWidth = (width * 0.5f) / m_zoom;
    const float halfHeight = (height * 0.5f) / m_zoom;

    m_visibleAABB.min = { m_position.x - halfWidth, m_position.y - halfHeight };
    m_visibleAABB.max = { m_position.x + halfWidth, m_position.y + halfHeight };

    const glm::mat4 projection = glm::ortho(-halfWidth, halfWidth, -halfHeight, halfHeight, -1.0f, 1.0f);
    const glm::mat4 view = glm::translate(glm::mat4(1.0f), glm::vec3(-m_position, 0.0f));
    m_viewProjectionMatrix = projection * view;

    m_dirty = false;
}
