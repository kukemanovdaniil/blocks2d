#include "Tile.hpp"

namespace Tile::Data
{
    const std::array<Block, BLOCK_TYPES_COUNT> BlockRegistry = {{
        {Type::Block::Air, false, false, 0},
        {Type::Block::Grass, true, true, 1},
        {Type::Block::Dirt, true, true, 0},
        {Type::Block::Stony_dirt, true, true, 2},
        {Type::Block::Stone, true, true, 4},
        {Type::Block::Iron_ore, true, true, 36},
        {Type::Block::Coal_ore, true, true, 20},
        {Type::Block::Basalt, true, true, 5},
        {Type::Block::Mantle, true, true, 6},
        {Type::Block::Crust, true, true, 9},
        {Type::Block::Crimsonite, true, true, 10},
        {Type::Block::Gravel, true, true, 3},
        {Type::Block::Oak, true, true, 7},
        {Type::Block::Leaves, true, false, 8}
    }};

    const std::array<Wall, WALL_TYPES_COUNT> WallRegistry = {{
        {Type::Wall::Air, 0},
        {Type::Wall::Grass, 1},
        {Type::Wall::Dirt, 0},
        {Type::Wall::Stony_dirt, 2},
        {Type::Wall::Stone, 4},
        {Type::Wall::Iron_ore, 36},
        {Type::Wall::Coal_ore, 20},
        {Type::Wall::Basalt, 5},
        {Type::Wall::Mantle, 6},
        {Type::Wall::Crust, 9},
        {Type::Wall::Crimsonite, 10},
        {Type::Wall::Gravel, 3},
        {Type::Wall::Oak, 7},
        {Type::Wall::Leaves, 8}
    }};
}
