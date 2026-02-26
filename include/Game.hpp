#pragma once

#include "Snake.hpp"
#include "World.hpp"
#include "Window.hpp"
#include "Textbox.hpp"

class Game
{
    private:
        Window m_window;
        World m_world;
        Snake m_snake;
        Textbox m_textbox;

        // Tracking time
        sf::Clock m_clock;
        sf::Time m_elapsed;
    public:
        Game();
        ~Game();

        void Update();
        void UpdateHUD();
        void Render();
        void HandleInput(const sf::Event& event);
        void Run();
        Window& getWindow();
};