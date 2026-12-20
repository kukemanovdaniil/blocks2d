#include "WorldGenerator.hpp"

#include <cmath>
#include "src/game/world/chunk/Chunk.hpp"
#include "src/game/world/chunk/tile/Tile.hpp"

namespace
{
    [[nodiscard]] constexpr uint32_t hashCoord(int x, uint32_t seed) noexcept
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

    m_surfaceNoise.SetSeed(baseSeed);
    m_surfaceNoise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    m_surfaceNoise.SetFractalType(FastNoiseLite::FractalType_FBm);
    m_surfaceNoise.SetFractalOctaves(4);
    m_surfaceNoise.SetFractalLacunarity(2.0f);
    m_surfaceNoise.SetFractalGain(0.48f);
    m_surfaceNoise.SetFrequency(0.010f);

    m_caveTunnel.SetSeed(baseSeed + 101);
    m_caveTunnel.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    m_caveTunnel.SetFractalType(FastNoiseLite::FractalType_Ridged);
    m_caveTunnel.SetFractalOctaves(2);
    m_caveTunnel.SetFrequency(0.022f);

    m_caveCavern.SetSeed(baseSeed + 202);
    m_caveCavern.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    m_caveCavern.SetFractalType(FastNoiseLite::FractalType_FBm);
    m_caveCavern.SetFractalOctaves(3);
    m_caveCavern.SetFrequency(0.018f);

    m_oreNoise.SetSeed(baseSeed + 303);
    m_oreNoise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    m_oreNoise.SetFrequency(0.11f);

    m_layerNoise.SetSeed(baseSeed + 404);
    m_layerNoise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    m_layerNoise.SetFrequency(0.05f);
}

int WorldGenerator::getSurfaceY(int worldX) const
{
    const float fx = static_cast<float>(worldX);
    const float mainHills = m_surfaceNoise.GetNoise(fx, 0.0f) * 22.0f;
    const float peaks = std::max(0.0f, m_surfaceNoise.GetNoise(fx * 0.45f, 120.0f)) * 26.0f;
    return 18 + static_cast<int>(mainHills + peaks);
}

void WorldGenerator::placeTree(Chunk& chunk, unsigned int localX, unsigned int baseLocalY, int worldX) const
{
    const uint32_t h = hashCoord(worldX, m_seed);
    const unsigned int trunkHeight = 4 + (h % 4);

    if (localX < 2 || localX + 2 >= ChunkConstants::CHUNK_W)
    {
        return;
    }
    if (baseLocalY + trunkHeight + 3 >= ChunkConstants::CHUNK_H)
    {
        return;
    }

    for (unsigned int dy = 0; dy < trunkHeight; ++dy)
    {
        chunk.setBlock(localX, baseLocalY + dy, Tile::Type::Block::Oak);
    }

    const unsigned int crownBase = baseLocalY + trunkHeight - 1;
    for (int dy = 0; dy <= 3; ++dy)
    {
        const int radius = (dy == 3) ? 1 : 2;
        for (int dx = -radius; dx <= radius; ++dx)
        {
            if (std::abs(dx) == 2 && (dy == 0 || dy == 2))
            {
                continue;
            }

            const unsigned int tx = static_cast<unsigned int>(static_cast<int>(localX) + dx);
            const unsigned int ty = crownBase + static_cast<unsigned int>(dy);

            if (chunk.getBlock(tx, ty) == Tile::Type::Block::Air)
            {
                chunk.setBlock(tx, ty, Tile::Type::Block::Leaves);
            }
        }
    }
}

void WorldGenerator::generateChunk(Chunk& chunk) const
{
    const glm::ivec2 baseBlock = chunk.getWorldBlockPos();

    constexpr unsigned int W = ChunkConstants::CHUNK_W;
    constexpr unsigned int H = ChunkConstants::CHUNK_H;

    for (unsigned int x = 0; x < W; ++x)
    {
        const int worldX = baseBlock.x + static_cast<int>(x);
        const float fx = static_cast<float>(worldX);
        const int surfaceY = getSurfaceY(worldX);

        const float layerJitter = m_layerNoise.GetNoise(fx, 0.0f);
        const int dirtThickness      = 4 + static_cast<int>((layerJitter + 1.0f) * 1.5f);
        const int stonyDirtThickness = 3 + static_cast<int>((layerJitter + 1.0f) * 1.5f);
        const int basaltStartDepth   = 52 + static_cast<int>(layerJitter * 10.0f);

        bool surfaceHasGrass = false;

        for (unsigned int y = 0; y < H; ++y)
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
                wallType  = Tile::Type::Wall::Dirt;
            }
            else if (depth <= dirtThickness)
            {
                blockType = Tile::Type::Block::Dirt;
                wallType  = Tile::Type::Wall::Dirt;
            }
            else if (depth <= dirtThickness + stonyDirtThickness)
            {
                blockType = Tile::Type::Block::Stony_dirt;
                wallType  = Tile::Type::Wall::Stony_dirt;
            }
            else if (depth >= basaltStartDepth)
            {
                blockType = Tile::Type::Block::Basalt;
                wallType  = Tile::Type::Wall::Basalt;
            }

            if (blockType == Tile::Type::Block::Stone || blockType == Tile::Type::Block::Basalt)
            {
                const float oreVal  = m_oreNoise.GetNoise(fx, fy);
                const float veinVal = m_oreNoise.GetNoise(fx + 500.0f, fy - 500.0f);

                if (veinVal > 0.68f)
                {
                    blockType = Tile::Type::Block::Gravel;
                }
                else if (oreVal > 0.72f && depth > 12)
                {
                    blockType = Tile::Type::Block::Coal_ore;
                }
                else if (oreVal < -0.75f && depth > 26)
                {
                    blockType = Tile::Type::Block::Iron_ore;
                }
            }

            const float tunnel = m_caveTunnel.GetNoise(fx, fy * 1.3f);
            const float cavern = m_caveCavern.GetNoise(fx, fy * 1.4f);

            const bool isTunnel = (tunnel > 0.68f) && (depth >= 4 || cavern > 0.35f);
            const bool isCavern = (cavern > 0.56f) && (depth >= 10);
            const bool isCave   = isTunnel || isCavern;

            if (depth > 0)
            {
                chunk.setWall(x, y, wallType);
            }

            if (!isCave)
            {
                chunk.setBlock(x, y, blockType);
                if (depth == 0)
                {
                    surfaceHasGrass = true;
                }
            }
        }

        if (surfaceHasGrass && surfaceY >= baseBlock.y && surfaceY + 1 < baseBlock.y + static_cast<int>(H))
        {
            const uint32_t treeRoll = hashCoord(worldX, m_seed + 999);
            if ((treeRoll % 9 == 0) &&
                (hashCoord(worldX - 1, m_seed + 999) % 9 != 0) &&
                (hashCoord(worldX - 2, m_seed + 999) % 9 != 0))
            {
                const unsigned int treeBaseLocalY = static_cast<unsigned int>(surfaceY - baseBlock.y + 1);
                placeTree(chunk, x, treeBaseLocalY, worldX);
            }
        }
    }
}
