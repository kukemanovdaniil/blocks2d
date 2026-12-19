#pragma once

#include <cstddef>
#include <functional>
#include <glm/vec2.hpp>

struct IVec2Hash
{
    [[nodiscard]] size_t operator()(const glm::ivec2& v) const noexcept
    {
        const size_t h1 = std::hash<int>{}(v.x);
        const size_t h2 = std::hash<int>{}(v.y);
        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};
