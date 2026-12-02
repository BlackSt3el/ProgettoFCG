#pragma once
#include <SFML/Graphics.hpp>
//------------------------------------ Levels ------------------------------------//
struct levelData{
    std::string levelDeco;
    std::string levelSolid;
    sf::Vector2f levelSpawnPoint;
}
static const levelData[2] = {
    {{"./../Cartella-risorse/Cave Story TileMaps/FirstCave_DecorationLayer.csv"},
    {"./../Cartella-risorse/Cave Story TileMaps/FirstCave_SolidBlocksLayer.csv"},
    sf::Vector2f({168.f, 128.f})},

    {{"./../Cartella-risorse/Cave Story TileMaps/secondCave_DecorationLayer.csv"},
    {"./../Cartella-risorse/Cave Story TileMaps/secondCave_SolidBlocksLayer.csv"},
    sf::Vector2f({168.f, 128.f})}
};
const std::string CaveSheet = "./../Cartella-risorse/Cave Story - Backgrounds - First Cave.png";
//------------------------------------ Levels ------------------------------------//
//------------------------------------ Window Settings ------------------------------------//
const int sight_width = 336;
const int sight_height = 256;
const sf::Vector2f viewSize = {static_cast<float>(sight_width), static_cast<float>(sight_height)};
inline sf::Vector2f levelSize{viewSize};//Size of the entire tilemap in pixels, it is overwritten when level is loaded
const int max_frame_rate = 180;
//------------------------------------ Window Settings ------------------------------------//

//------------------------------------ Physics ------------------------------------//
const float accel = 415.f;
const float air_accel = 155.f;
const float entity_velocity_cap = 80.f;
const float friction = 250.f;
const float jump_speed = 125.f;
const float gravity_held = 155.f;
const float gravity = 390.f;
const float max_fall_speed= 150.f;
const float delta = 0.001f;//Small difference in position, otherwise collision on the y axis would be too strict 
const float slope_snap_distance = 4.f; // max drop (px) the player is glued to a slope when walking down
const float wall_margin = 3.f;
//------------------------------------ Physics ------------------------------------//

//------------------------------------ Textures ------------------------------------//
enum class Directions {Left, Right, UpRight, UpLeft, DownRight, DownLeft};
const float FrameTime = 0.2f; //seconds per frame of animations
//------------------------------------ Textures ------------------------------------//

//------------------------------------ Quote Data ------------------------------------//
const int SPRITE_WIDTH = 16; 
const int SPRITE_HEIGHT = 16;
const sf::Vector2i QUOTE_ORIGIN{68,122};
const std::string quoteTexturePath= "./../Cartella-risorse/DoukutsuCharSprites.png";
const sf::Vector2f hitboxSize = {SPRITE_WIDTH/2, SPRITE_HEIGHT};
//------------------------------------ Quote Data ------------------------------------//

//------------------------------------ Bullet Data ------------------------------------//
const float bullet_speed = 600.f;
const float bullet_lifetime = 0.25f;   // seconds; speed * lifetime = range
const int   max_bullets = 100;
//------------------------------------ Bullet Data ------------------------------------//

//------------------------------------ Guns ------------------------------------//
struct GunPosition {
    sf::IntRect rect;      // position and size in the texture sheet
    sf::Vector2f offset;   // hand position from the character's center, in unscaled pixels
};
//------------------------------------ Guns ------------------------------------//

//------------------------------------ Polar Star ------------------------------------//

//polar star is 9x3 and the right looking sprite is at 58,27
static const GunPosition polarStar[6] ={
    {sf::IntRect ({53,11}, {9,3}), sf::Vector2f({-6.5f, 4.5f})},//left
    {sf::IntRect ({58,27}, {9,3}), sf::Vector2f({6.5f, 4.5f})},//right
    {sf::IntRect ({58,50}, {3,7}), sf::Vector2f({3.5f, -6.f})},//upRight
    {sf::IntRect ({59,34}, {3,7}), sf::Vector2f({-3.5f, -6.f})},//upLeft
    {sf::IntRect ({55,87}, {3,7}), sf::Vector2f({0.5f, 6.5f})},//downRight
    {sf::IntRect ({62,71}, {3,7}), sf::Vector2f({-0.5f, 6.5f})},//downLeft
};

const sf::IntRect PSspritePos{{128,232},{SPRITE_WIDTH, SPRITE_HEIGHT}};

//------------------------------------ Polar Star ------------------------------------//


