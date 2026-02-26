#pragma once

#include <SFML/Graphics.hpp>

struct SnakeSegment
{
    SnakeSegment(int x, int y) : position(x,y) {}
    sf::Vector2i position;
    enum class Direction
    {
        None, // 0
        Up,   // 1
        Down, // 2
        Left, // 3
        Right,// 4
    };
};

class Snake
{
    private:
        int m_lives {3}; // Lives
        int m_score {0}; // Score
        int m_speed = 15; // Speed
        bool m_lost; // Losing state
        sf::RectangleShape m_bodyRect; // shape used in rendering
        SnakeSegment::Direction m_dir; // Current direction
        std::vector<SnakeSegment> m_snakeBody; // Segment vector
        int m_size; // Size of the graphics

    public:
        Snake(int l_blockSize);
        ~Snake();

        // Helper methods
        void SetDirection(SnakeSegment::Direction l_dir);
        //SnakeSegment::Direction GetDirection();
        SnakeSegment::Direction GetPhysicalDirection();
        int GetSpeed();
        sf::Vector2i GetPosition();
        int GetLives();
        int GetScore();
        void IncreaseScore();
        bool HasLost();

        void Lose(); // Handle losing here
        void ToggleLost();

        void Extend(); // Grow the snake
        void ResetBody();
        void HandleLoss(); // Reset to starting position

        void Move(); // Movement method
        void Tick(); // Update method
        void Cut(int l_segments); // Method for cutting snake
        void Render(sf::RenderWindow& l_window);
        void CheckCollision();
};