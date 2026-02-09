#include "World.hpp"

World::World(sf::Vector2u l_windSize)
{
    m_blockSize = 16;
    m_windowSize = l_windSize;
    std::random_device rd{};
    std::seed_seq ss{ rd(), rd(), rd(), rd(), rd(), rd(), rd(), rd() }; // get 8 integers
    // of random numbers from std::random_device for our seed
    mt.seed(ss);
    World::RespawnApple();
    m_appleShape.setFillColor(sf::Color::Red);
    m_appleShape.setRadius(m_blockSize/2);

    for (int i = 0; i < 4; ++i)
    {
        m_bounds[i].setFillColor(sf::Color::Red);
        if(!((i+1) % 2))
            m_bounds[i].setSize({sf::Vector2f(m_windowSize.x, m_blockSize)}); // top & bottom walls
        else
            m_bounds[i].setSize({sf::Vector2f(m_blockSize, m_windowSize.y)}); // left & right walls
        if(i < 2)
            m_bounds[i].setPosition({0,0});
        else
        {
            m_bounds[i].setOrigin(m_bounds[i].getSize());
            m_bounds[i].setPosition({sf::Vector2f(m_windowSize)});
        }
    }
        /*
        the mapping is:
i = 0 → left wall: size = (block, H), origin stays (0,0), position (0,0) ⇒ occupies x ∈ [0, block) and y ∈ [0, H)

i = 1 → top wall: size = (W, block), origin (0,0), position (0,0) ⇒ occupies x ∈ [0, W) and y ∈ [0, block)

i = 2 → right wall: size = (block, H), origin set to (block, H), position (W, H) ⇒ occupies x ∈ [W - block, W) and y ∈ [0, H)

i = 3 → bottom wall: size = (W, block), origin set to (W, block), position (W, H) ⇒ occupies x ∈ [0, W) and y ∈ [H - block, H)
        */
}

World::~World() {}

void World::RespawnApple()
{
    int max_x = (m_windowSize.x/m_blockSize) - 2;
    int max_y = (m_windowSize.y/m_blockSize) - 2;
    //m_item = sf::Vector2i( rand() % max_x + 1, rand() % max_y + 1);

    // Create a reusable random number generator that generates uniform numbers between 1 and max.x and max.y
    std::uniform_int_distribution range_x{1, max_x};
    std::uniform_int_distribution range_y{1, max_y};
    
    int rand_x = range_x(mt);
    int rand_y = range_y(mt);

    m_item = sf::Vector2i( rand_x, rand_y );
    m_appleShape.setPosition (sf::Vector2f(m_item * m_blockSize));
}

void World::Update(Snake& l_player)
{
    if(l_player.GetPosition() == m_item)
    {
        l_player.Extend();
        l_player.IncreaseScore();
        RespawnApple();
    }

    int gridSize_x = m_windowSize.x/m_blockSize;
    int gridSize_y = m_windowSize.y/m_blockSize;

    if(l_player.GetPosition().x <= 0 ||
       l_player.GetPosition().y <= 0 ||
       l_player.GetPosition().x >= gridSize_x - 1 ||
       l_player.GetPosition().y >= gridSize_y - 1)
    {
        l_player.Lose();
         RespawnApple();
    }
}

void World::Render(sf::RenderWindow& l_window)
{
    for(int i = 0; i < 4; ++i)
        l_window.draw(m_bounds[i]);
    l_window.draw(m_appleShape);
}

int World::GetBlockSize() { return m_blockSize; }