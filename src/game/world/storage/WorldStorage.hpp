#pragma once

#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>
#include "src/game/world/info/WorldInfo.hpp"

class WorldStorage
{
public:
    [[nodiscard]] static std::optional<WorldInfo> createWorld(std::string_view worldName, uint32_t seed);

    [[nodiscard]] static std::optional<WorldInfo> loadWorldInfo(std::string_view folderName);

    static bool saveWorldInfo(const WorldInfo& info);

    [[nodiscard]] static std::vector<WorldInfo> listAllWorlds();
};
