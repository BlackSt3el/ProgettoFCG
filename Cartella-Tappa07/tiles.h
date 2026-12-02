#pragma once

#include <SFML/Graphics.hpp>
#include "constants.h"
#include <algorithm>
#include <fstream>
#include <sstream>
#include <vector>

enum class TileType {
    Empty, Solid,
    
    SlopeRightBottom, SlopeRightTop, SlopeLeftBottom, SlopeLeftTop,

    CeilRightBottom, CeilRightTop, CeilLeftBottom, CeilLeftTop,

    Door
};

inline bool isFloorSlope(TileType t){return t >= TileType::SlopeRightBottom&&t <= TileType::SlopeLeftTop;}
inline bool isCeilSlope(TileType t){return t >= TileType::CeilRightBottom&&t <= TileType::CeilLeftTop;}

bool loadCsvLevel(std::string csvPath, std::vector<int>& tiles, unsigned& width, unsigned& height);

class TileMap : public sf::Drawable, public sf::Transformable
{
public:
    bool load(const std::filesystem::path& tileset, sf::Vector2u tileSize, const int* tiles, unsigned int width, unsigned int height)
    {
        // load the tileset texture
        if (!m_tileset.loadFromFile(tileset))
            return false;

        // resize the vertex array to fit the level size
        m_vertices.setPrimitiveType(sf::PrimitiveType::Triangles);
        m_vertices.resize(width * height * 6);

        // populate the vertex array, with two triangles per tile
        for (unsigned int i = 0; i < width; ++i)
        {
            for (unsigned int j = 0; j < height; ++j)
            {
                // get the current tile number
                const int tileNumber = tiles[i + j * width];//first element of each row, it goes column by column, Tiled  IDs start from 1 so I might have to subtract 1 to make it fit
                if(tileNumber < 0) continue;   // empty cell: leave its quad collapsed
                // find its position in the tileset texture
                const int tu = tileNumber % (m_tileset.getSize().x / tileSize.x);
                const int tv = tileNumber / (m_tileset.getSize().x / tileSize.x);

                // get a pointer to the triangles' vertices of the current tile
                sf::Vertex* triangles = &m_vertices[(i + j * width) * 6];//each tile is 2 triangles which means 6 vertices

                // define the 6 corners of the two triangles
                triangles[0].position = sf::Vector2f(i * tileSize.x, j * tileSize.y);
                triangles[1].position = sf::Vector2f((i + 1) * tileSize.x, j * tileSize.y);
                triangles[2].position = sf::Vector2f(i * tileSize.x, (j + 1) * tileSize.y);
                triangles[3].position = sf::Vector2f(i * tileSize.x, (j + 1) * tileSize.y);
                triangles[4].position = sf::Vector2f((i + 1) * tileSize.x, j * tileSize.y);
                triangles[5].position = sf::Vector2f((i + 1) * tileSize.x, (j + 1) * tileSize.y);

                // define the 6 matching texture coordinates
                triangles[0].texCoords = sf::Vector2f(tu * tileSize.x, tv * tileSize.y);
                triangles[1].texCoords = sf::Vector2f((tu + 1) * tileSize.x, tv * tileSize.y);
                triangles[2].texCoords = sf::Vector2f(tu * tileSize.x, (tv + 1) * tileSize.y);
                triangles[3].texCoords = sf::Vector2f(tu * tileSize.x, (tv + 1) * tileSize.y);
                triangles[4].texCoords = sf::Vector2f((tu + 1) * tileSize.x, tv * tileSize.y);
                triangles[5].texCoords = sf::Vector2f((tu + 1) * tileSize.x, (tv + 1) * tileSize.y);
            }
        }

        return true;
    }

private:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override
    {
        // apply the transform
        states.transform *= getTransform();

        // apply the tileset texture
        states.texture = &m_tileset;

        // draw the vertex array
        target.draw(m_vertices, states);
    }

    sf::VertexArray m_vertices;
    sf::Texture     m_tileset;
};

struct Level
{
    std::vector<int> solidLevelIDs;
    std::vector<int> decorationLevelIDs;
    TileMap solidLevelSprites;
    TileMap decorationLevelSprites;
    int width = 0, height = 0;
    int levelWarp = 0;//which level the warp warps to
    sf::Vector2f spawnPoint;
    //Converts 1D array coordinates into 2D array coordinates and checks if tile should be solid or not
    TileType evaluateType(int tx, int ty){
        if(tx<0 || ty<0 || tx >= width || ty>= height)return TileType::Empty;
        unsigned index = ty*width + tx;
        int TileID = solidLevelIDs[index]; 

        //Special Tiles
        if(decorationLevelIDs[index]==26)return TileType::Door;

        //Ceiling slope tiles
        if(TileID==3)return TileType::CeilLeftTop;
        if(TileID==2)return TileType::CeilLeftBottom;
        if(TileID==5)return TileType::CeilRightBottom;
        if(TileID==4)return TileType::CeilRightTop;
        
        //Floor slope tiles
        if(TileID==18)return TileType::SlopeLeftTop;
        if(TileID==19)return TileType::SlopeLeftBottom;
        if(TileID==20)return TileType::SlopeRightBottom;
        if(TileID==21)return TileType::SlopeRightTop;
        
        if(TileID<0)return TileType::Empty;
        
        else return TileType::Solid; 
    }

    bool isSolid(int tx, int ty){
        return evaluateType(tx, ty) == TileType::Solid;
    }
};

float slopeTileHeight(TileType t, int tx, int ty, float xPos);