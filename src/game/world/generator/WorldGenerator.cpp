#include "WorldGenerator.hpp"
#include "engine/log/Log.hpp"
#include "src/game/world/chunk/Chunk.hpp"
#include "src/game/world/chunk/tile/Tile.hpp"
#include <cstdlib>

namespace {
    constexpr int BASE_SURFACE_Y = 22;
    constexpr float HEIGHT_AMPLITUDE = 28.0f;
    constexpr int DIRT_DEPTH = 4;

    constexpr float CAVE_THRESHOLD = 0.25f;
    constexpr float COAL_THRESHOLD = 0.82f;
    constexpr float IRON_THRESHOLD = 0.93f;
    constexpr int COAL_MIN_DEPTH = 20;
    constexpr int IRON_MIN_DEPTH = 45;
    constexpr int BASALT_MIN_DEPTH = 200;
    constexpr int MANTLE_MIN_DEPTH = 450;
    constexpr int CRUST_MIN_DEPTH = 700;
    constexpr int CRIMSONITE_MIN_DEPTH = 725;

    constexpr int TREE_CHANCE_MOD = 3;
    constexpr int MAX_CROWN_RADIUS = 2;

    [[nodiscard]] constexpr uint32_t hashX(int x, uint32_t seed) noexcept {
        uint32_t h = static_cast<uint32_t>(x) * 374761393u + seed * 668265263u;
        h = (h ^ (h >> 13)) * 1274126177u;
        return h ^ (h >> 16);
    }
}

WorldGenerator::WorldGenerator(uint32_t seed) : m_seed(seed) {
    configureNoises();
}

void WorldGenerator::setSeed(uint32_t seed) {
    m_seed = seed;
    configureNoises();
}

void WorldGenerator::configureNoises() {
    const int baseSeed = static_cast<int>(m_seed);

    m_heightNoise.SetSeed(baseSeed);
    m_heightNoise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    m_heightNoise.SetFractalType(FastNoiseLite::FractalType_FBm);
    m_heightNoise.SetFractalOctaves(3);
    m_heightNoise.SetFrequency(0.005f);

    m_caveNoise.SetSeed(baseSeed + 100);
    m_caveNoise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    m_caveNoise.SetFractalType(FastNoiseLite::FractalType_FBm);
    m_caveNoise.SetFractalOctaves(2);
    m_caveNoise.SetFrequency(0.035f);

    m_oreNoise.SetSeed(baseSeed + 200);
    m_oreNoise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    m_oreNoise.SetFrequency(0.04f);
}

int WorldGenerator::calculateSurfaceY(const float fx) const {
    return BASE_SURFACE_Y + static_cast<int>(m_heightNoise.GetNoise(fx, 0.0f) * HEIGHT_AMPLITUDE);
}

void WorldGenerator::placeTree(Chunk& chunk, int localX, int baseLocalY, int worldX) const {
    const int trunkHeight = 4 + static_cast<int>(hashX(worldX, m_seed) % 4);
    const int chunkW = static_cast<int>(ChunkConstants::CHUNK_W);
    const int chunkH = static_cast<int>(ChunkConstants::CHUNK_H);

    if (localX >= 0 && localX < chunkW) {
        for (int dy = 0; dy < trunkHeight; ++dy) {
            const int ty = baseLocalY + dy;
            if (ty >= 0 && ty < chunkH) {
                chunk.setWall(static_cast<unsigned int>(localX), static_cast<unsigned int>(ty), Tile::Type::Wall::Oak);
            }
        }
    }

    const int crownY = baseLocalY + trunkHeight - 1;
    for (int dy = 0; dy <= 2; ++dy) {
        const int ty = crownY + dy;
        if (ty < 0 || ty >= chunkH) {
            continue;
        }

        const int radius = (dy == 2) ? 1 : MAX_CROWN_RADIUS;
        for (int dx = -radius; dx <= radius; ++dx) {
            const int tx = localX + dx;
            if (tx < 0 || tx >= chunkW) {
                continue;
            }

            const auto ux = static_cast<unsigned int>(tx);
            const auto uy = static_cast<unsigned int>(ty);
            if (chunk.getBlock(ux, uy) == Tile::Type::Block::Air) {
                chunk.setBlock(ux, uy, Tile::Type::Block::Leaves);
            }
        }
    }
}

void WorldGenerator::generateGround(Chunk& chunk) const {
    const glm::ivec2 baseBlock = chunk.getWorldBlockPos();

    for (unsigned int x = 0; x < ChunkConstants::CHUNK_W; ++x) {
        const int worldX = baseBlock.x + static_cast<int>(x);
        const float fx = static_cast<float>(worldX);
        const int surfaceY = calculateSurfaceY(fx);

        const uint32_t colHash = hashX(worldX, m_seed);
        const int dirtDepth = DIRT_DEPTH + static_cast<int>(colHash % 2u);
        const int basaltDepth = BASALT_MIN_DEPTH + static_cast<int>((colHash >> 8) % 6u);
        const int mantleDepth = MANTLE_MIN_DEPTH + static_cast<int>((colHash >> 8) % 6u);
        const int crustDepth = CRUST_MIN_DEPTH + static_cast<int>((colHash >> 4) % 6u);
        const int crimsoniteDepth = CRIMSONITE_MIN_DEPTH + static_cast<int>((colHash >> 4) % 6u);

        for (unsigned int y = 0; y < ChunkConstants::CHUNK_H; ++y) {
            const int worldY = baseBlock.y + static_cast<int>(y);
            if (worldY > surfaceY) {
                continue;
            }

            const float fy = static_cast<float>(worldY);
            const int depth = surfaceY - worldY;

            Tile::Type::Block blockType = Tile::Type::Block::Stone;
            Tile::Type::Wall wallType = Tile::Type::Wall::Stone;

            if (depth == 0) {
                blockType = Tile::Type::Block::Grass;
                wallType = Tile::Type::Wall::Grass;
            } else if (depth <= dirtDepth) {
                blockType = Tile::Type::Block::Dirt;
                wallType = Tile::Type::Wall::Dirt;
            } else if (depth >= basaltDepth && depth <= mantleDepth) {
                blockType = Tile::Type::Block::Basalt;
                wallType = Tile::Type::Wall::Basalt;
            } else if (depth >= mantleDepth && depth <= crustDepth) {
                blockType = Tile::Type::Block::Mantle;
                wallType = Tile::Type::Wall::Mantle;
            } else if (depth >= crustDepth && depth <= crimsoniteDepth) {
                blockType = Tile::Type::Block::Crust;
                wallType = Tile::Type::Wall::Crust;
            } else if (depth >= crimsoniteDepth) {
                blockType = Tile::Type::Block::Crimsonite;
                wallType = Tile::Type::Wall::Crimsonite;
            }   

            if (depth > dirtDepth && depth < basaltDepth) {
                if (depth >= IRON_MIN_DEPTH && m_oreNoise.GetNoise(fx + 500.0f, fy) > IRON_THRESHOLD) {
                    blockType = Tile::Type::Block::Iron_ore;
                } else if (depth >= COAL_MIN_DEPTH && m_oreNoise.GetNoise(fx, fy) > COAL_THRESHOLD) {
                    blockType = Tile::Type::Block::Coal_ore;
                }
            }
            
            float caveBonus = std::min(static_cast<float>(depth) / 1000.0f, 0.67f);
            if (depth <= basaltDepth )
            {
                if (!(depth >= crustDepth && depth <= crimsoniteDepth))
                {
                    if (m_caveNoise.GetNoise(fx, fy) > CAVE_THRESHOLD)
                    {
                        blockType = Tile::Type::Block::Air;
                    }
                }
            } else
            {
                if ((m_caveNoise.GetNoise(fx, fy) + caveBonus / 1.0f) > CAVE_THRESHOLD)
                {
                    blockType = Tile::Type::Block::Air;
                }
            }

            
            chunk.setBlock(x, y, blockType);
            chunk.setWall(x, y, wallType);
        }
    }
}


void WorldGenerator::generateVegetation(Chunk& chunk) const {
    const glm::ivec2 baseBlock = chunk.getWorldBlockPos();
    const int chunkW = static_cast<int>(ChunkConstants::CHUNK_W);
    const int chunkH = static_cast<int>(ChunkConstants::CHUNK_H);

    for (int x = -MAX_CROWN_RADIUS; x < chunkW + MAX_CROWN_RADIUS; ++x) {
        const int worldX = baseBlock.x + x;
        if (hashX(worldX, m_seed) % TREE_CHANCE_MOD != 0) {
            continue;
        }

        const float fx = static_cast<float>(worldX);
        const int surfaceY = calculateSurfaceY(fx);
        const int surfaceLocalY = surfaceY - baseBlock.y;

        if (m_caveNoise.GetNoise(fx, static_cast<float>(surfaceY)) > CAVE_THRESHOLD) {
            continue;
        }

        if (surfaceLocalY + 7 >= 0 && surfaceLocalY + 1 < chunkH) {
            placeTree(chunk, x, surfaceLocalY + 1, worldX);
        }
    }
}

void WorldGenerator::generateChunk(Chunk& chunk) const {
    generateGround(chunk);
    generateVegetation(chunk);
}
