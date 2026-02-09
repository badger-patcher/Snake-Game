#include "Window.hpp"
#include <optional>

Window::Window(){ Setup("Window", sf::Vector2u(640,480)); }

Window::Window(const std::string& l_title, const sf::Vector2u& l_size)
{
    Setup(l_title, l_size);
}

Window::~Window() { Destroy(); }

void Window::Setup(const std::string& l_title, const sf::Vector2u& l_size)
{
    m_windowTitle = l_title;
    m_windowSize = l_size;
    m_isFullscreen = false;
    m_isDone = false;
    Create();
}

void Window::Create() 
{
    auto state = (m_isFullscreen ? sf::State::Fullscreen : sf::State::Windowed);
    m_window.create(sf::VideoMode({m_windowSize.x, m_windowSize.y}), m_windowTitle, state);
}

void Window::Destroy()
{
    m_window.close();
}

void Window::Update(std::function<void(const sf::Event&)> handler)
{
    while (const std::optional<sf::Event> event = m_window.pollEvent()) // pollEvent returns a std::optional<sf::Event>
    {
        if (event->is<sf::Event::Closed>())
            m_isDone = true;
        else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            if (keyPressed->scancode == sf::Keyboard::Scan::F5)
                ToggleFullscreen();
    
    handler(*event); // forward to Game
    }
}

void Window::ToggleFullscreen()
{
    m_isFullscreen = !m_isFullscreen;
    Destroy();
    Create();
}

void Window::BeginDraw()
{
    m_window.clear(sf::Color::Black);
}

void Window::EndDraw()
{
    m_window.display();
}

bool Window::isDone() { return m_isDone; }
bool Window::isFullscreen() { return m_isFullscreen; }
sf::Vector2u Window::GetWindowSize() { return m_windowSize; }

void Window::Draw(const sf::Drawable& l_drawable)
{
    m_window.draw(l_drawable, sf::RenderStates{});
}

void Window::fpsLimit(unsigned int l)
{
    m_window.setFramerateLimit(l); // l FPS cap
}

sf::RenderWindow& Window::GetRenderWindow() { return m_window; }