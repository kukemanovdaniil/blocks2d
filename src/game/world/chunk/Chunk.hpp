#pragma once

#include <vector>
#include "src/game/world/tile/Tile.hpp"

namespace ChunkConstants
{
    constexpr unsigned int CHUNK_WIDTH = 32;
    constexpr unsigned int CHUNK_HEIGHT = 32;
    constexpr unsigned int CHUNK_SIZE = CHUNK_WIDTH * CHUNK_HEIGHT;
}

class Chunk {
public:
    void updateGeometry();

    [[nodiscard]] int getLocalX() noexcept { return m_x; }
    [[nodiscard]] float getGlobalX() const noexcept;
    [[nodiscard]] TileType::Wall getLocalWall(unsigned int x, unsigned int y) noexcept;
    [[nodiscard]] TileType::Block getLocalBlock(unsigned int x, unsigned int y) noexcept;
    


    // SETTERS
    void setLocalBlock(unsigned int x, unsigned int y, BlockType type) noexcept;
    void setLocalX(int x) noexcept { m_x = x; }
    void setLocalWall(unsigned int x, unsigned int y, WallType type) noexcept;


    
    // OTHER
    void draw(sf::RenderTarget& target, const sf::Texture& atlas) const { target.draw(m_mesh, &atlas); }
    
private:
    int m_x{0};

    Block blocks[CHUNK_SIZE] = {BlockType::Air};
    Wall walls[CHUNK_SIZE] = {WallType::None};
};