#include "WorldManager.hpp"

#include <cmath>

namespace
{
    [[nodiscard]] constexpr int floorDiv(int a, int b) noexcept
    {
        int res = a / b;
        int rem = a % b;
        if (rem != 0 && ((rem < 0) != (b < 0)))
        {
            --res;
        }
        return res;
    }

    [[nodiscard]] constexpr unsigned int floorMod(int a, int b) noexcept
    {
        int rem = a % b;
        if (rem < 0)
        {
            rem += (b < 0) ? -b : b;
        }
        return static_cast<unsigned int>(rem);
    }
}

Chunk& WorldManager::createChunk(glm::ivec2 chunkPos)
{
    auto [it, inserted] = m_chunks.try_emplace(chunkPos, std::make_unique<Chunk>(chunkPos));
    if (inserted)
    {
        generateTestTerrain(*it->second);
    }
    return *it->second;
}

void WorldManager::removeChunk(glm::ivec2 chunkPos)
{
    m_chunks.erase(chunkPos);
}

Chunk* WorldManager::getChunk(glm::ivec2 chunkPos) noexcept
{
    const auto it = m_chunks.find(chunkPos);
    return (it != m_chunks.end()) ? it->second.get() : nullptr;
}

const Chunk* WorldManager::getChunk(glm::ivec2 chunkPos) const noexcept
{
    const auto it = m_chunks.find(chunkPos);
    return (it != m_chunks.end()) ? it->second.get() : nullptr;
}

Tile::Type::Block WorldManager::getBlock(int worldX, int worldY) const noexcept
{
    const glm::ivec2 chunkPos{
        floorDiv(worldX, static_cast<int>(ChunkConstants::CHUNK_W)),
        floorDiv(worldY, static_cast<int>(ChunkConstants::CHUNK_H))
    };

    const Chunk* chunk = getChunk(chunkPos);
    if (!chunk)
    {
        return Tile::Type::Block::Air;
    }

    const unsigned int localX = floorMod(worldX, static_cast<int>(ChunkConstants::CHUNK_W));
    const unsigned int localY = floorMod(worldY, static_cast<int>(ChunkConstants::CHUNK_H));
    return chunk->getBlock(localX, localY);
}

void WorldManager::setBlock(int worldX, int worldY, Tile::Type::Block type) noexcept
{
    const glm::ivec2 chunkPos{
        floorDiv(worldX, static_cast<int>(ChunkConstants::CHUNK_W)),
        floorDiv(worldY, static_cast<int>(ChunkConstants::CHUNK_H))
    };

    Chunk* chunk = getChunk(chunkPos);
    if (!chunk)
    {
        return;
    }

    const unsigned int localX = floorMod(worldX, static_cast<int>(ChunkConstants::CHUNK_W));
    const unsigned int localY = floorMod(worldY, static_cast<int>(ChunkConstants::CHUNK_H));
    chunk->setBlock(localX, localY, type);
}

void WorldManager::generateTestTerrain(Chunk& chunk)
{
    const glm::ivec2 baseBlock = chunk.getWorldBlockPos();

    for (unsigned int x = 0; x < ChunkConstants::CHUNK_W; ++x)
    {
        const int worldX = baseBlock.x + static_cast<int>(x);

        const int surfaceY = 20 + static_cast<int>(std::sin(worldX * 0.1f) * 6.0f);

        for (unsigned int y = 0; y < ChunkConstants::CHUNK_H; ++y)
        {
            const int worldY = baseBlock.y + static_cast<int>(y);

            if (worldY > surfaceY)
            {
                continue;
            }
            else if (worldY == surfaceY)
            {
                chunk.setBlock(x, y, Tile::Type::Block::Grass);
                chunk.setWall(x, y, Tile::Type::Wall::Dirt);
            }
            else if (worldY > surfaceY - 5)
            {
                chunk.setBlock(x, y, Tile::Type::Block::Dirt);
                chunk.setWall(x, y, Tile::Type::Wall::Dirt);
            }
            else
            {
                chunk.setBlock(x, y, Tile::Type::Block::Stone);
                chunk.setWall(x, y, Tile::Type::Wall::Stone);
            }
        }
    }
}
