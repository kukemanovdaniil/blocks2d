#include "ChunkRenderer.hpp"

#include "src/game/world/WorldManager.hpp"
#include "src/game/world/chunk/Chunk.hpp"
#include "src/game/world/chunk/tile/Tile.hpp"

namespace
{
    void pushTexturedQuad(std::vector<Vertex>& vertices, std::vector<uint32_t>& indices,
                          float x, float y, float size, const glm::vec4& color,
                          unsigned int texIndex, int atlasWidth, int atlasHeight)
    {
        const uint32_t baseIndex = static_cast<uint32_t>(vertices.size());

        const int cols = atlasWidth / static_cast<int>(Tile::TEX_SIZE);
        const int col = static_cast<int>(texIndex) % cols;
        const int row = static_cast<int>(texIndex) / cols;
        
        const float pxMin = static_cast<float>(col * Tile::TEX_SIZE);
        const float pxMax = pxMin + static_cast<float>(Tile::TEX_SIZE);
        
        const float pyTop = static_cast<float>(atlasHeight - row * Tile::TEX_SIZE);
        const float pyBottom = pyTop - static_cast<float>(Tile::TEX_SIZE);
        
        const float uMin = pxMin / static_cast<float>(atlasWidth);
        const float uMax = pxMax / static_cast<float>(atlasWidth);
        const float vMin = pyBottom / static_cast<float>(atlasHeight);
        const float vMax = pyTop / static_cast<float>(atlasHeight);

        vertices.push_back({ { x + size, y + size }, color, { uMax, vMax } });
        vertices.push_back({ { x + size, y }, color, { uMax, vMin } });
        vertices.push_back({ { x, y }, color, { uMin, vMin } });
        vertices.push_back({ { x, y + size }, color, { uMin, vMax } });

        indices.push_back(baseIndex + 0);
        indices.push_back(baseIndex + 1);
        indices.push_back(baseIndex + 3);
        indices.push_back(baseIndex + 1);
        indices.push_back(baseIndex + 2);
        indices.push_back(baseIndex + 3);
    }
}

void ChunkRenderer::render(WorldManager& world, RenderManager& renderer, const Texture& atlas)
{
    const auto& chunks = world.getChunks();

    std::erase_if(m_meshes, [&chunks](const auto& pair) {
        return !chunks.contains(pair.first);
    });

    for (const auto& [pos, chunkPtr] : chunks)
    {
        if (!chunkPtr || chunkPtr->isEmpty())
        {
            continue;
        }

        if (chunkPtr->isDirty())
        {
            rebuildMesh(*chunkPtr, m_meshes[pos], atlas);
            chunkPtr->clearDirty();
        }

        const auto it = m_meshes.find(pos);
        if (it != m_meshes.end() && !it->second.isEmpty())
        {
            renderer.drawMesh(it->second, atlas);
        }
    }
}

void ChunkRenderer::rebuildMesh(const Chunk& chunk, RenderMesh& mesh, const Texture& atlas)
{
    m_vertexBuffer.clear();
    m_indexBuffer.clear();

    if (!atlas.isValid())
    {
        return;
    }

    const glm::vec2 basePos = chunk.getWorldPixelPos();
    constexpr float tileSize = static_cast<float>(Tile::TILE_SIZE);
    constexpr glm::vec4 blockTint{ 1.0f, 1.0f, 1.0f, 1.0f };
    constexpr glm::vec4 wallTint{ 0.55f, 0.55f, 0.55f, 1.0f };

    const int atlasW = atlas.getWidth();
    const int atlasH = atlas.getHeight();

    for (unsigned int y = 0; y < ChunkConstants::CHUNK_H; ++y)
    {
        for (unsigned int x = 0; x < ChunkConstants::CHUNK_W; ++x)
        {
            const Tile::Type::Block blockType = chunk.getBlock(x, y);
            const Tile::Type::Wall wallType = chunk.getWall(x, y);

            const float worldX = basePos.x + static_cast<float>(x) * tileSize;
            const float worldY = basePos.y + static_cast<float>(y) * tileSize;

            if (wallType != Tile::Type::Wall::Air && !Tile::Data::getBlock(blockType).hidesBehind)
            {
                const unsigned int wallTex = Tile::Data::getWall(wallType).texIndex;
                pushTexturedQuad(m_vertexBuffer, m_indexBuffer, worldX, worldY, tileSize, wallTint, wallTex, atlasW, atlasH);
            }

            if (blockType != Tile::Type::Block::Air)
            {
                const unsigned int blockTex = Tile::Data::getBlock(blockType).texIndex;
                pushTexturedQuad(m_vertexBuffer, m_indexBuffer, worldX, worldY, tileSize, blockTint, blockTex, atlasW, atlasH);
            }
        }
    }

    mesh.upload(m_vertexBuffer, m_indexBuffer);
}
