#pragma once

#include <cstdint>

namespace TileConstants
{
    constexpr unsigned int TILE_SIZE = 32;
    constexpr unsigned int TEX_SIZE = 16;
}

namespace TileType
{
    enum class Block : uint8_t
    {
        Air = 0,
        Grass,
        Dirt,
        Stone
    };

    enum class Wall : uint8_t
    {
        Air = 0,
        Grass,
        Dirt,
        Stone
    };
}