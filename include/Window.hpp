#pragma once

#include <string>
#include <SFML/Graphics.hpp>
#include <functional>

class Window
{
    private:
       void Setup(const std::string& l_title, const sf::Vector2u& l_size);
       void Create();
       void Destroy();

       sf::RenderWindow m_window;
       sf::Vector2u m_windowSize;
       std::string m_windowTitle;
       bool m_isDone;
       bool m_isFullscreen;

    public:
       Window();

       Window(const std::string& l_title, const sf::Vector2u& l_size);
       ~Window();

       void BeginDraw(); // Clear the window
       void EndDraw(); // Display the changes

       void Update(std::function<void(const sf::Event&)> handler);
       bool isDone();
       bool isFullscreen();
       sf::Vector2u GetWindowSize();

       void ToggleFullscreen();
       
       void Draw(const sf::Drawable& l_drawable);

       void fpsLimit(unsigned int l);

       sf::RenderWindow& GetRenderWindow();
};