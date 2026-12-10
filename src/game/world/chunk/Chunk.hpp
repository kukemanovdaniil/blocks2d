#pragma once

#include <array>
#include <cstdint>
#include <glm/vec2.hpp>

#include "src/game/world/chunk/tile/Tile.hpp"

namespace ChunkConstants
{
    constexpr unsigned int CHUNK_W = 64;
    constexpr unsigned int CHUNK_H = 64;
    constexpr unsigned int CHUNK_SIZE = CHUNK_W * CHUNK_H;

    constexpr unsigned int CHUNK_W_PIXELS = CHUNK_W * Tile::TILE_SIZE;
    constexpr unsigned int CHUNK_H_PIXELS = CHUNK_H * Tile::TILE_SIZE;
}

class Chunk
{
public:
    explicit Chunk(glm::ivec2 chunkPos = { 0, 0 }) noexcept;

    [[nodiscard]] Tile::Type::Block getBlock(unsigned int x, unsigned int y) const noexcept;
    [[nodiscard]] Tile::Type::Wall getWall(unsigned int x, unsigned int y) const noexcept;

    void setBlock(unsigned int x, unsigned int y, Tile::Type::Block type) noexcept;
    void setWall(unsigned int x, unsigned int y, Tile::Type::Wall type) noexcept;

    [[nodiscard]] glm::ivec2 getChunkPos() const noexcept { return m_chunkPos; }
    [[nodiscard]] glm::ivec2 getWorldBlockPos() const noexcept;
    [[nodiscard]] glm::vec2 getWorldPixelPos() const noexcept;

    [[nodiscard]] bool isDirty() const noexcept { return m_isDirty; }
    void clearDirty() noexcept { m_isDirty = false; }
    [[nodiscard]] bool isEmpty() const noexcept { return m_nonAirCount == 0; }

private:
    [[nodiscard]] static constexpr size_t getIndex(unsigned int x, unsigned int y) noexcept
    {
        return static_cast<size_t>(y) * ChunkConstants::CHUNK_W + static_cast<size_t>(x);
    }

    glm::ivec2 m_chunkPos{ 0, 0 };
    unsigned int m_nonAirCount = 0;
    bool m_isDirty = true;

    std::array<Tile::Type::Block, ChunkConstants::CHUNK_SIZE> m_blocks{};
    std::array<Tile::Type::Wall, ChunkConstants::CHUNK_SIZE> m_walls{};
};
