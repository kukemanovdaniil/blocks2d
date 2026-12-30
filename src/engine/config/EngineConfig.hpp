#pragma once

#include <glm/vec2.hpp>

#include "src/engine/config/CMakeConfig.hpp"

namespace EngineConfig
{
    inline constexpr glm::ivec2 DEFAULT_WINDOW_SIZE{ 1280, 720 };
    inline constexpr const char* WINDOW_TITLE = EngineConfig::CMake::FULL_TITLE;
}
