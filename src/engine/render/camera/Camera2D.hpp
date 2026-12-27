#pragma once
#include <glm/glm.hpp>
#include "src/engine/math/AABB.hpp"

class Camera2D
{
public:
    Camera2D() = default;

    void setPosition(const glm::vec2& position);
    void move(const glm::vec2& offset);
    void setZoom(float zoom);

    [[nodiscard]] const glm::vec2& getPosition() const noexcept { return m_position; }
    [[nodiscard]] float getZoom() const noexcept { return m_zoom; }
    [[nodiscard]] const glm::mat4& getViewProjectionMatrix();
    [[nodiscard]] const AABB& getVisibleAABB();

private:
    void recalculateMatrices(float width, float height);

    glm::vec2 m_position = { 0.0f, 0.0f };
    float m_zoom = 1.0f;
    float m_lastWidth = 0.0f;
    float m_lastHeight = 0.0f;

    glm::mat4 m_viewProjectionMatrix = glm::mat4(1.0f);
    bool m_dirty = true;
    AABB m_visibleAABB;
};
