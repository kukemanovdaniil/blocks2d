#pragma once

#include <cstdint>
#include <FastNoiseLite.h>

class Chunk;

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
};
