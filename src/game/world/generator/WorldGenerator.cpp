#include "WorldGenerator.hpp"
#include "engine/log/Log.hpp"
#include "src/game/world/chunk/Chunk.hpp"
#include "src/game/world/chunk/tile/Tile.hpp"
#include <cstdlib>

namespace {
    constexpr float HEIGHT_AMPLITUDE = 28.0f;

    constexpr float CAVE_THRESHOLD = 0.25f;
    constexpr float COAL_THRESHOLD = 0.82f;
    constexpr float IRON_THRESHOLD = 0.93f;
    constexpr float NETHER_CAVE_THRESHOLD = -0.15f;

    constexpr float LAYER_BLEND_AMPLITUDE = 25.0f;
    constexpr float VOID_BLEND_AMPLITUDE = 55.0f;
    constexpr float CRUST_BLEND_AMPLITUDE = 4.0f;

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

    m_netherNoise.SetSeed(baseSeed + 300);
    m_netherNoise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    m_netherNoise.SetFractalType(FastNoiseLite::FractalType_FBm);
    m_netherNoise.SetFractalOctaves(3);
    m_netherNoise.SetFrequency(0.015f);
}

int WorldGenerator::calculateSurfaceY(const float fx) const {
    return WorldLayerConstants::BASE_SURFACE_Y + static_cast<int>(m_heightNoise.GetNoise(fx, 0.0f) * HEIGHT_AMPLITUDE);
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
        const int dirtDepth = WorldLayerConstants::DIRT_DEPTH + static_cast<int>(colHash % 2u);
        const int basaltDepth = WorldLayerConstants::BASALT_MIN_DEPTH + static_cast<int>((colHash >> 4) % 6u);
        const int mantleDepth = WorldLayerConstants::MANTLE_MIN_DEPTH + static_cast<int>((colHash >> 8) % 6u);
        const int crustDepth = WorldLayerConstants::CRUST_MIN_DEPTH + static_cast<int>((colHash >> 12) % 6u);
        const int crimsoniteDepth = WorldLayerConstants::CRIMSONITE_MIN_DEPTH + static_cast<int>((colHash >> 16) % 6u);
        const int voidDepth = WorldLayerConstants::NETHER_VOID_DEPTH + static_cast<int>((colHash >> 20) % 12u);

        for (unsigned int y = 0; y < ChunkConstants::CHUNK_H; ++y) {
            const int worldY = baseBlock.y + static_cast<int>(y);
            if (worldY > surfaceY) {
                continue;
            }

            const float fy = static_cast<float>(worldY);
            const int depth = surfaceY - worldY;

            if (depth >= voidDepth) {
                continue;
            }

            const float blendNoise = m_oreNoise.GetNoise(fx * 1.5f + 1000.0f, fy * 1.5f);
            const float fDepth = static_cast<float>(depth);

            const float blendedDepth = fDepth + blendNoise * LAYER_BLEND_AMPLITUDE;
            const float blendedVoidDepth = fDepth + blendNoise * VOID_BLEND_AMPLITUDE;
            const float crustBlendedDepth = fDepth + blendNoise * CRUST_BLEND_AMPLITUDE;

            Tile::Type::Block blockType = Tile::Type::Block::Air;
            Tile::Type::Wall wallType = Tile::Type::Wall::Air;

            if (depth == 0) {
                blockType = Tile::Type::Block::Grass;
                wallType  = Tile::Type::Wall::Grass;
            } else if (depth <= dirtDepth) {
                blockType = Tile::Type::Block::Dirt;
                wallType  = Tile::Type::Wall::Dirt;
            } else if (blendedDepth < static_cast<float>(basaltDepth)) {
                blockType = Tile::Type::Block::Stone;
                wallType  = Tile::Type::Wall::Stone;
            } else if (blendedDepth < static_cast<float>(mantleDepth)) {
                blockType = Tile::Type::Block::Basalt;
                wallType  = Tile::Type::Wall::Basalt;
            } else if (crustBlendedDepth < static_cast<float>(crustDepth)) {
                blockType = Tile::Type::Block::Mantle;
                wallType  = Tile::Type::Wall::Mantle;
            } else if (crustBlendedDepth < static_cast<float>(crimsoniteDepth)) {
                blockType = Tile::Type::Block::Crust;
                wallType  = Tile::Type::Wall::Crust;
            } else {
                blockType = Tile::Type::Block::Crimsonite;
                wallType  = Tile::Type::Wall::Crimsonite;
            }

            if (blockType == Tile::Type::Block::Crust) {
                chunk.setBlock(x, y, blockType);
                chunk.setWall(x, y, wallType);
                continue;
            }

            if (blockType == Tile::Type::Block::Stone) {
                if (depth >= WorldLayerConstants::IRON_MIN_DEPTH && m_oreNoise.GetNoise(fx + 500.0f, fy) > IRON_THRESHOLD) {
                    blockType = Tile::Type::Block::Iron_ore;
                } else if (depth >= WorldLayerConstants::COAL_MIN_DEPTH && m_oreNoise.GetNoise(fx, fy) > COAL_THRESHOLD) {
                    blockType = Tile::Type::Block::Coal_ore;
                }
            }
            
            if (blockType == Tile::Type::Block::Crimsonite) {
                const float netherNoise = m_netherNoise.GetNoise(fx * 0.5f, fy * 1.8f);

                const int distFromCeiling = depth - crimsoniteDepth;
                const float ceilingDensity = (distFromCeiling < 12)
                    ? (1.0f - static_cast<float>(distFromCeiling) / 18.0f) * 0.65f
                    : 0.0f;

                float voidDecay = 0.0f;
                if (depth > WorldLayerConstants::NETHER_FADE_START_DEPTH) {
                    const float t = static_cast<float>(depth - WorldLayerConstants::NETHER_FADE_START_DEPTH) /
                                    static_cast<float>(voidDepth - WorldLayerConstants::NETHER_FADE_START_DEPTH);
                    voidDecay = t * 1.15f;
                }

                if (netherNoise - ceilingDensity + voidDecay > NETHER_CAVE_THRESHOLD) {
                    blockType = Tile::Type::Block::Air;

                    if (blendedVoidDepth > WorldLayerConstants::NETHER_FADE_START_DEPTH + 120) {
                        wallType = Tile::Type::Wall::Air;
                    }
                }
            } else {
                const float caveBonus = (depth > basaltDepth)
                    ? std::min(static_cast<float>(depth) / 2500.0f, 0.45f)
                    : 0.0f;

                if (m_caveNoise.GetNoise(fx, fy) + caveBonus > CAVE_THRESHOLD) {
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
