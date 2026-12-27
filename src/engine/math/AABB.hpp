#pragma once

#include <glm/vec2.hpp>

struct AABB
{
    glm::vec2 min{ 0.0f, 0.0f };
    glm::vec2 max{ 0.0f, 0.0f };

    [[nodiscard]] constexpr bool intersects(const AABB& other) const noexcept
    {
        return (min.x <= other.max.x && max.x >= other.min.x) &&
               (min.y <= other.max.y && max.y >= other.min.y);
    }

    [[nodiscard]] constexpr bool contains(const glm::vec2& point) const noexcept
    {
        return (point.x >= min.x && point.x <= max.x) &&
               (point.y >= min.y && point.y <= max.y);
    }
};