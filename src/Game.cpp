#include "Game.hpp"
#include <iostream>

Game::Game()
: m_window("Keeda", sf::Vector2u({800, 600})),
  m_world(m_window.GetWindowSize()),
  m_snake(m_world.GetBlockSize())
{
    auto winSize = m_window.GetWindowSize();
    m_textbox.Setup(5, 14, 350, sf::Vector2f(winSize.x - 350, 0));
    m_textbox.Add("Seeded PRNG with:" + std::to_string(time(NULL)));
}

Game::~Game() {}

void Game::UpdateHUD()
{
    m_textbox.SetLines({
        "Score : " + std::to_string(m_snake.GetScore()),
        "Lives : " + std::to_string(m_snake.GetLives()),
        "Speed : " + std::to_string(m_snake.GetSpeed())
    });
}

void Game::Update()
{
    sf::Time dt = m_clock.restart();
    m_elapsed += dt;

    sf::Time timestep = sf::seconds(1.0f/m_snake.GetSpeed());  // in how much time is 1 move executed
    
    while (m_elapsed >= timestep)
    {
        m_snake.Tick();
        m_world.Update(m_snake);
        Game::UpdateHUD();
        m_elapsed -= timestep;
        if (m_snake.HasLost())
            m_snake.HandleLoss();
    }
}

void Game::Render()
{
    m_window.BeginDraw();
    // Render here.
    m_world.Render(m_window.GetRenderWindow());
    m_snake.Render(m_window.GetRenderWindow());
    m_textbox.Render(m_window.GetRenderWindow());

    m_window.EndDraw();
}

void Game::HandleInput(const sf::Event& event)
{
    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
    {
        switch (keyPressed->code)
        {
            case sf::Keyboard::Key::W:
                if (m_snake.GetPhysicalDirection() != SnakeSegment::Direction::Down)
                    m_snake.SetDirection(SnakeSegment::Direction::Up);
                break;
            
            case sf::Keyboard::Key::S:
                if (m_snake.GetPhysicalDirection() != SnakeSegment::Direction::Up)
                    m_snake.SetDirection(SnakeSegment::Direction::Down);
                break;

            case sf::Keyboard::Key::A:
                if (m_snake.GetPhysicalDirection() != SnakeSegment::Direction::Right)
                    m_snake.SetDirection(SnakeSegment::Direction::Left);
                break;

            case sf::Keyboard::Key::D:
                if (m_snake.GetPhysicalDirection() != SnakeSegment::Direction::Left)
                    m_snake.SetDirection(SnakeSegment::Direction::Right);
                break;

            default:
                break;
        }
    }
}

void Game::Run()
{
    while (!m_window.isDone())
    {
        m_window.Update([this](const sf::Event& e)
        {
            HandleInput(e);
        });

        Game::Update();
        Game::Render();
    }
}

Window& Game::getWindow() { return m_window; }