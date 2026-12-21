#include "WorldGenerator.hpp"

#include <cstdlib>
#include "src/game/world/chunk/Chunk.hpp"
#include "src/game/world/chunk/tile/Tile.hpp"

namespace
{
    [[nodiscard]] constexpr uint32_t hashX(int x, uint32_t seed) noexcept
    {
        uint32_t h = static_cast<uint32_t>(x) * 374761393u + seed * 668265263u;
        h = (h ^ (h >> 13)) * 1274126177u;
        return h ^ (h >> 16);
    }
}

WorldGenerator::WorldGenerator(uint32_t seed)
    : m_seed(seed)
{
    configureNoises();
}

void WorldGenerator::setSeed(uint32_t seed)
{
    m_seed = seed;
    configureNoises();
}

void WorldGenerator::configureNoises()
{
    const int baseSeed = static_cast<int>(m_seed);

    m_heightNoise.SetSeed(baseSeed);
    m_heightNoise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    m_heightNoise.SetFractalType(FastNoiseLite::FractalType_FBm);
    m_heightNoise.SetFractalOctaves(3);
    m_heightNoise.SetFrequency(0.007f);

    m_caveNoise.SetSeed(baseSeed + 100);
    m_caveNoise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    m_caveNoise.SetFractalType(FastNoiseLite::FractalType_FBm);
    m_caveNoise.SetFractalOctaves(2);
    m_caveNoise.SetFrequency(0.035f);

    m_oreNoise.SetSeed(baseSeed + 200);
    m_oreNoise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    m_oreNoise.SetFrequency(0.12f);
}

int WorldGenerator::calculateSurfaceY(const float fx) const
{
    const int surfaceY = 22 + static_cast<int>(m_heightNoise.GetNoise(fx, 0.0f) * 23.0f);
    return surfaceY;
}

void WorldGenerator::placeTree(Chunk& chunk, unsigned int localX, unsigned int baseLocalY, int worldX) const
{
    const unsigned int trunkHeight = 4 + (hashX(worldX, m_seed) % 3);

    if (localX < 2 || localX + 2 >= ChunkConstants::CHUNK_W ||
        baseLocalY + trunkHeight + 2 >= ChunkConstants::CHUNK_H)
    {
        return;
    }

    for (unsigned int dy = 0; dy < trunkHeight; ++dy)
    {
        chunk.setWall(localX, baseLocalY + dy, Tile::Type::Wall::Oak);
    }

    const unsigned int crownY = baseLocalY + trunkHeight - 1;
    for (int dy = 0; dy <= 2; ++dy)
    {
        const int radius = (dy == 2) ? 1 : 2;
        for (int dx = -radius; dx <= radius; ++dx)
        {
            const unsigned int tx = static_cast<unsigned int>(static_cast<int>(localX) + dx);
            const unsigned int ty = crownY + static_cast<unsigned int>(dy);

            if (chunk.getBlock(tx, ty) == Tile::Type::Block::Air)
            {
                chunk.setBlock(tx, ty, Tile::Type::Block::Leaves);
            }
        }
    }
}

void WorldGenerator::generateGround(Chunk& chunk) const
{
    const glm::ivec2 baseBlock = chunk.getWorldBlockPos();

    for (unsigned int x = 0; x < ChunkConstants::CHUNK_W; ++x)
    {
        const int worldX = baseBlock.x + static_cast<int>(x);
        const float fx = static_cast<float>(worldX);
        const int surfaceY = calculateSurfaceY(fx);

        for (unsigned int y = 0; y < ChunkConstants::CHUNK_H; ++y)
        {
            const int worldY = baseBlock.y + static_cast<int>(y);
            if (worldY > surfaceY)
            {
                continue;
            }

            const float fy = static_cast<float>(worldY);
            const int depth = surfaceY - worldY;

            Tile::Type::Block blockType = Tile::Type::Block::Stone;
            Tile::Type::Wall wallType   = Tile::Type::Wall::Stone;

            if (depth == 0)
            {
                blockType = Tile::Type::Block::Grass;
                wallType  = Tile::Type::Wall::Grass;
            }
            else if (depth >= 1 && depth <= 4)
            {
                blockType = Tile::Type::Block::Dirt;
                wallType  = Tile::Type::Wall::Dirt;
            }

            if (m_caveNoise.GetNoise(fx, fy) > 0.35f)
            {
                blockType = Tile::Type::Block::Air;
            }

            chunk.setBlock(x, y, blockType);
            chunk.setWall(x, y, wallType);
        }
    }
}

void WorldGenerator::generateVegetation(Chunk& chunk) const
{
    const glm::ivec2 baseBlock = chunk.getWorldBlockPos();

    for (unsigned int x = 0; x < ChunkConstants::CHUNK_W; ++x)
    {
        const int worldX = baseBlock.x + static_cast<int>(x);
        const float fx = static_cast<float>(worldX);
        const int surfaceY = calculateSurfaceY(fx);

        if (surfaceY < baseBlock.y || surfaceY + 1 >= baseBlock.y + static_cast<int>(ChunkConstants::CHUNK_H))
        {
            continue;
        }

        const unsigned int surfaceLocalY = static_cast<unsigned int>(surfaceY - baseBlock.y);

        if (chunk.getBlock(x, surfaceLocalY) == Tile::Type::Block::Grass)
        {
            if (hashX(worldX, m_seed) % 3 == 0)
            {
                placeTree(chunk, x, surfaceLocalY + 1, worldX);
            }
        }
    }
}


void WorldGenerator::generateChunk(Chunk& chunk) const
{
    generateGround(chunk);
    generateVegetation(chunk);
}
