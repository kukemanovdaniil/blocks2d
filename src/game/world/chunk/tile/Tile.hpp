#pragma once

#include <cstdint>
#include <cstddef>
#include <array>

namespace Tile
{
    constexpr unsigned int TILE_SIZE = 1;
    constexpr unsigned int TEX_SIZE = 16;

    namespace Type
    {
        enum class Block : uint8_t
        {
            Air = 0,
            Grass,
            Dirt,
            Stony_dirt,
            Stone,
            Iron_ore,
            Coal_ore,
            Basalt,
            Mantle,
            Crust,
            Crimsonite,
            Gravel,
            Oak,
            Leaves,

            Count
        };

        enum class Wall : uint8_t
        {
            Air = 0,
            Grass,
            Dirt,
            Stony_dirt,
            Stone,
            Iron_ore,
            Coal_ore,
            Basalt,
            Mantle,
            Crust,
            Crimsonite,
            Gravel,
            Oak,
            Leaves,

            Count
        };
    }

    namespace Data
    {
        constexpr size_t BLOCK_TYPES_COUNT = static_cast<size_t>(Type::Block::Count); 
        constexpr size_t WALL_TYPES_COUNT = static_cast<size_t>(Type::Wall::Count); 

        struct Block {
            Tile::Type::Block type;
            bool isSolid;
            bool hidesBehind;
            unsigned int texIndex;
        };
        
        struct Wall {
            Tile::Type::Wall type;
            unsigned int texIndex;
        };

        extern const std::array<Block, BLOCK_TYPES_COUNT> BlockRegistry;
        extern const std::array<Wall, WALL_TYPES_COUNT> WallRegistry;

        [[nodiscard]] constexpr const Block& getBlock(Type::Block type) noexcept
        {
            return BlockRegistry[static_cast<size_t>(type)];
        }
        
        [[nodiscard]] constexpr const Wall& getWall(Type::Wall type) noexcept
        {
            return WallRegistry[static_cast<size_t>(type)];
        }
    }
}