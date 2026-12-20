#pragma once

#include <cstdint>
#include <FastNoiseLite.h>

class Chunk;

class WorldGenerator
{
public:
    explicit WorldGenerator(uint32_t seed = 1337);

    void setSeed(uint32_t seed);
    [[nodiscard]] uint32_t getSeed() const noexcept { return m_seed; }

    void generateChunk(Chunk& chunk) const;

private:
    void configureNoises();
    [[nodiscard]] int getSurfaceY(int worldX) const;
    void placeTree(Chunk& chunk, unsigned int localX, unsigned int baseLocalY, int worldX) const;

    uint32_t m_seed = 1337;

    FastNoiseLite m_surfaceNoise;
    FastNoiseLite m_caveTunnel;
    FastNoiseLite m_caveCavern;
    FastNoiseLite m_oreNoise;
    FastNoiseLite m_layerNoise;
};
