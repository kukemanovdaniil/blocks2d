#include "Chunk.hpp"

Chunk::Chunk(glm::ivec2 chunkPos) noexcept
    : m_chunkPos(chunkPos)
{
}

Tile::Type::Block Chunk::getBlock(unsigned int x, unsigned int y) const noexcept
{
    if (x >= ChunkConstants::CHUNK_W || y >= ChunkConstants::CHUNK_H)
    {
        return Tile::Type::Block::Air;
    }
    return m_blocks[getIndex(x, y)];
}

Tile::Type::Wall Chunk::getWall(unsigned int x, unsigned int y) const noexcept
{
    if (x >= ChunkConstants::CHUNK_W || y >= ChunkConstants::CHUNK_H)
    {
        return Tile::Type::Wall::Air;
    }
    return m_walls[getIndex(x, y)];
}

void Chunk::setBlock(unsigned int x, unsigned int y, Tile::Type::Block type) noexcept
{
    if (x >= ChunkConstants::CHUNK_W || y >= ChunkConstants::CHUNK_H)
    {
        return;
    }

    const size_t idx = getIndex(x, y);
    if (m_blocks[idx] == type)
    {
        return;
    }

    const bool wasOccupied = (m_blocks[idx] != Tile::Type::Block::Air) || (m_walls[idx] != Tile::Type::Wall::Air);
    m_blocks[idx] = type;
    const bool isOccupied = (m_blocks[idx] != Tile::Type::Block::Air) || (m_walls[idx] != Tile::Type::Wall::Air);

    if (!wasOccupied && isOccupied)
    {
        ++m_nonAirCount;
    }
    else if (wasOccupied && !isOccupied)
    {
        --m_nonAirCount;
    }

    m_isDirty = true;
}

void Chunk::setWall(unsigned int x, unsigned int y, Tile::Type::Wall type) noexcept
{
    if (x >= ChunkConstants::CHUNK_W || y >= ChunkConstants::CHUNK_H)
    {
        return;
    }

    const size_t idx = getIndex(x, y);
    if (m_walls[idx] == type)
    {
        return;
    }

    const bool wasOccupied = (m_blocks[idx] != Tile::Type::Block::Air) || (m_walls[idx] != Tile::Type::Wall::Air);
    m_walls[idx] = type;
    const bool isOccupied = (m_blocks[idx] != Tile::Type::Block::Air) || (m_walls[idx] != Tile::Type::Wall::Air);

    if (!wasOccupied && isOccupied)
    {
        ++m_nonAirCount;
    }
    else if (wasOccupied && !isOccupied)
    {
        --m_nonAirCount;
    }

    m_isDirty = true;
}

glm::ivec2 Chunk::getWorldBlockPos() const noexcept
{
    return {
        m_chunkPos.x * static_cast<int>(ChunkConstants::CHUNK_W),
        m_chunkPos.y * static_cast<int>(ChunkConstants::CHUNK_H)
    };
}

glm::vec2 Chunk::getWorldPixelPos() const noexcept
{
    return {
        static_cast<float>(m_chunkPos.x * static_cast<int>(ChunkConstants::CHUNK_W_PIXELS)),
        static_cast<float>(m_chunkPos.y * static_cast<int>(ChunkConstants::CHUNK_H_PIXELS))
    };
}
