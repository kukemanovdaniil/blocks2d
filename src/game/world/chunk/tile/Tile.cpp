#include "Tile.hpp"

namespace Tile::Data
{
    extern const std::array<Block, BLOCK_TYPES_COUNT> BlockRegistry = {{
        {Type::Block::Air, false, false, 0},
        {Type::Block::Grass, true, true, 1},
        {Type::Block::Dirt, true, true, 2},
        {Type::Block::Stone, true, true, 3}
    }};

    extern const std::array<Wall, WALL_TYPES_COUNT> WallRegistry = {{
        {Type::Wall::Air, 0},
        {Type::Wall::Grass, 1},
        {Type::Wall::Dirt, 2},
        {Type::Wall::Stone, 3}
    }};
}
