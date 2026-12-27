#pragma once

#include <cstdint>
#include <FastNoiseLite.h>

class Chunk;

namespace WorldLayerConstants
{
    inline constexpr int BASE_SURFACE_Y          = 22;
    inline constexpr int DIRT_DEPTH              = 4;
    inline constexpr int COAL_MIN_DEPTH          = 20;
    inline constexpr int IRON_MIN_DEPTH          = 45;
    inline constexpr int BASALT_MIN_DEPTH        = 200;
    inline constexpr int MANTLE_MIN_DEPTH        = 550;
    inline constexpr int CRUST_MIN_DEPTH         = 950;
    inline constexpr int CRIMSONITE_MIN_DEPTH    = 1000;
    inline constexpr int NETHER_FADE_START_DEPTH = 1455;
    inline constexpr int NETHER_VOID_DEPTH       = 1790;

    [[nodiscard]] constexpr float depthToWorldY(int depth) noexcept
    {
        return static_cast<float>(BASE_SURFACE_Y - depth);
    }
}

class WorldGenerator
{
public:
    explicit WorldGenerator(uint32_t seed = 0);

    void setSeed(uint32_t seed);
    [[nodiscard]] uint32_t getSeed() const noexcept { return m_seed; }

    void generateChunk(Chunk& chunk) const;

private:
    void configureNoises();
    [[nodiscard]] int calculateSurfaceY(float fx) const;
    void placeTree(Chunk& chunk, int localX, int baseLocalY, int worldX) const;

    void generateGround(Chunk& chunk) const;
    void generateVegetation(Chunk& chunk) const;

    uint32_t m_seed = 0;

    FastNoiseLite m_heightNoise;
    FastNoiseLite m_caveNoise;
    FastNoiseLite m_oreNoise;
    FastNoiseLite m_netherNoise;
};
