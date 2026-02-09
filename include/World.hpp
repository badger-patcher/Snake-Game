#pragma once

#include "Snake.hpp"
#include <random>

class World
{
    private:
        sf::Vector2u m_windowSize;
        sf::Vector2i m_item;
        int m_blockSize;
        std::mt19937 mt; // Mersenne Twister for World::RespawnApple()

        sf::CircleShape m_appleShape;
        sf::RectangleShape m_bounds[4];
    
    public:
        World(sf::Vector2u l_windSize);
        ~World();

        int GetBlockSize();

        void RespawnApple();

        void Update(Snake& l_player);
        void Render(sf::RenderWindow& l_window);
};