#pragma once

#include <cstdint>
#include <glm/vec2.hpp>
#include <string>

struct WorldInfo
{
    std::string name;
    std::string folderName;
    uint32_t seed = 1337;
    uint64_t playTimeTicks = 0;
    glm::vec2 spawnPoint{ 0.0f, 60.0f };
    float zoom = 8.0f;
};
