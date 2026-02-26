#include "Snake.hpp"

Snake::Snake(int l_blockSize)
{
    m_size = l_blockSize;
    m_bodyRect.setSize(sf::Vector2f(m_size - 1, m_size - 1));
    ResetBody();
}
Snake::~Snake(){}

void Snake::HandleLoss()
{
    --m_lives;

    if (m_lives < 0)
    {
        m_lives = 3;
        m_score = 0;
    }

    ResetBody();
}

void Snake::ResetBody()
{
    m_snakeBody.clear();

    m_snakeBody.push_back(SnakeSegment(5,7));
    m_snakeBody.push_back(SnakeSegment(5,6));
    m_snakeBody.push_back(SnakeSegment(5,5));

    SetDirection(SnakeSegment::Direction::None); // Start off still
    m_lost = false;
}

void Snake::SetDirection(SnakeSegment::Direction l_dir) { m_dir = l_dir; }
//SnakeSegment::Direction Snake::GetDirection() { return m_dir; }
SnakeSegment::Direction Snake::GetPhysicalDirection()
{
    if(m_snakeBody.size() <= 1)
        return SnakeSegment::Direction::None;
    SnakeSegment& head = m_snakeBody[0];
    SnakeSegment& neck = m_snakeBody[1];

    if( head.position.x == neck.position.x)
        return (head.position.y > neck.position.y ?
        SnakeSegment::Direction::Down : SnakeSegment::Direction::Up);
    else if( head.position.y == neck.position.y)
        return (head.position.x > neck.position.x ?
        SnakeSegment::Direction::Right : SnakeSegment::Direction::Left);
    
    return SnakeSegment::Direction::None;
}
int Snake::GetSpeed() { return m_speed; }

sf::Vector2i Snake::GetPosition()
{
    return (!m_snakeBody.empty() ? m_snakeBody.front().position : sf::Vector2i(1,1));
}

int Snake::GetLives() { return m_lives; }
int Snake::GetScore() { return m_score; }

void Snake::IncreaseScore() { m_score += 1; }
bool Snake::HasLost() { return m_lost; }
void Snake::Lose() { m_lost = true; }
void Snake::ToggleLost() { m_lost = !m_lost; }

void Snake::Extend()
{
    if (m_snakeBody.empty())
        return;
    SnakeSegment& tail_head = m_snakeBody[m_snakeBody.size() - 1];  // tail_head = The last segment of the snake
    if (m_snakeBody.size() > 1)
    {
        SnakeSegment& tail_bone = m_snakeBody[m_snakeBody.size() - 2]; // tail_bone = The second last segment of the snake or the segment before the tail
        // Case 1: Tail is vertical (same x coordinate)  
        if(tail_head.position.x == tail_bone.position.x)
        {
            if(tail_head.position.y > tail_bone.position.y) // tail is moving down
            {
                m_snakeBody.push_back(SnakeSegment(tail_head.position.x, tail_head.position.y+1));
            }
            else // tail is moving up
            {
                m_snakeBody.push_back(SnakeSegment(tail_head.position.x, tail_head.position.y-1));
            }
        }
        // Case 2: Tail is horizontal (same y coordinate)
        if(tail_head.position.y == tail_bone.position.y)
        {
            if(tail_head.position.x > tail_bone.position.x) // tail moving RIGHT
            {
                m_snakeBody.push_back(SnakeSegment(tail_head.position.x+1, tail_head.position.y));
            }
            else // tail moving LEFT
            {
                m_snakeBody.push_back(SnakeSegment(tail_head.position.x-1, tail_head.position.y));
            }
        }
    }
}

void Snake::Tick()
{
    if (m_snakeBody.empty())
       return;
    if (m_dir == SnakeSegment::Direction::None)
       return;
    Move();
    CheckCollision();
}

void Snake::Move()
{
    for (int i = static_cast<int>(m_snakeBody.size())-1; i > 0; --i)
        m_snakeBody[i].position = m_snakeBody[i-1].position;
    if (m_dir == SnakeSegment::Direction::Left)
        --m_snakeBody[0].position.x;
    else if (m_dir == SnakeSegment::Direction::Right)
        ++m_snakeBody[0].position.x;
    else if (m_dir == SnakeSegment::Direction::Up)
        --m_snakeBody[0].position.y;
    else if (m_dir == SnakeSegment::Direction::Down)
        ++m_snakeBody[0].position.y;
}

void Snake::CheckCollision()
{
    if (m_snakeBody.size() < 5)  // for collision with istelf the snake needs at least 5 segments
        return;
    SnakeSegment& head = m_snakeBody.front();
    for (auto itr = m_snakeBody.begin() + 1; itr != m_snakeBody.end(); ++itr)
    {
        if (itr->position == head.position)
        {
            int segments = m_snakeBody.end() - itr;
            Cut(segments);
            break;
        }
    }
}

void Snake::Cut(int l_segments)
{
    for (int i = 0; i < l_segments; ++i)
        m_snakeBody.pop_back();
    --m_lives;
    if (!m_lives)
    {
        Lose();
        return;
    }
}

void Snake::Render(sf::RenderWindow& l_window)
{
    if (m_snakeBody.empty())
        return;
    auto head = m_snakeBody.begin();
    m_bodyRect.setFillColor(sf::Color::Yellow);
    m_bodyRect.setPosition(sf::Vector2f(head->position) * float(m_size));
    l_window.draw(m_bodyRect);

    m_bodyRect.setFillColor(sf::Color::Green);
    for(auto itr = head + 1; itr != m_snakeBody.end(); ++itr)
    {
        m_bodyRect.setPosition(sf::Vector2f(itr->position) * float(m_size));
        l_window.draw(m_bodyRect);
    }
}