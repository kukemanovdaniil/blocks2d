#pragma once

#include <cstdint>
#include <unordered_map>
#include <vector>
#include <glm/vec2.hpp>

#include "src/engine/math/Vec2Hash.hpp"
#include "src/engine/render/RenderManager.hpp"
#include "src/engine/render/texture/Texture.hpp"

class Chunk;
class WorldManager;
class Camera2D;

class ChunkRenderer
{
public:
    ChunkRenderer() = default;
    ~ChunkRenderer() = default;

    ChunkRenderer(const ChunkRenderer&) = delete;
    ChunkRenderer& operator=(const ChunkRenderer&) = delete;

    void render(WorldManager& world, RenderManager& renderer, const Texture& atlas, Camera2D& camera);

private:
    void rebuildMesh(const Chunk& chunk, RenderMesh& mesh, const Texture& atlas);

    std::unordered_map<glm::ivec2, RenderMesh, IVec2Hash> m_meshes;
    std::vector<Vertex> m_vertexBuffer;
    std::vector<uint32_t> m_indexBuffer;
};
