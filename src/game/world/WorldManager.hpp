#pragma once

#include <glm/vec2.hpp>
#include <memory>
#include <unordered_map>

#include "src/engine/math/Vec2Hash.hpp"
#include "src/game/world/chunk/Chunk.hpp"
#include "src/game/world/generator/WorldGenerator.hpp"

class WorldManager
{
public:
    explicit WorldManager(uint32_t seed = 0) : m_generator(seed) {}
    ~WorldManager() = default;

    WorldManager(const WorldManager&) = delete;
    WorldManager& operator=(const WorldManager&) = delete;

    Chunk& createChunk(glm::ivec2 chunkPos);
    void removeChunk(glm::ivec2 chunkPos);

    [[nodiscard]] Chunk* getChunk(glm::ivec2 chunkPos) noexcept;
    [[nodiscard]] const Chunk* getChunk(glm::ivec2 chunkPos) const noexcept;

    [[nodiscard]] const auto& getChunks() const noexcept { return m_chunks; }

    [[nodiscard]] Tile::Type::Block getBlock(int worldX, int worldY) const noexcept;
    void setBlock(int worldX, int worldY, Tile::Type::Block type) noexcept;

private:
    WorldGenerator m_generator;
    std::unordered_map<glm::ivec2, std::unique_ptr<Chunk>, IVec2Hash> m_chunks;
};
