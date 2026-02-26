#include "Textbox.hpp"

Textbox::Textbox()
{
    Setup(5, 9, 200, sf::Vector2f(0,0));
}

Textbox::Textbox(int l_visible, int l_charSize, int l_width, sf::Vector2f l_screenPos)
{
    Setup(l_visible, l_charSize, l_width, l_screenPos);
}
Textbox::~Textbox() { Clear(); }

void Textbox::Setup(int l_visible, int l_charSize, int l_width, sf::Vector2f l_screenPos)
{
    m_numVisible = l_visible;

    sf::Vector2f l_offset(2.0f, 2.0f);

    if (!m_font.openFromFile("Rogbold-3llGM.otf"))
    {
    throw std::runtime_error("Failed to load font");
    }
    m_content.setFont(m_font);
    //m_content.setString("");
    m_content.setCharacterSize(l_charSize);
    m_content.setFillColor(sf::Color::White);
    m_content.setPosition(l_screenPos + l_offset);

    m_backdrop.setSize(sf::Vector2f(l_width, (m_numVisible * (l_charSize*1.2f))));
    m_backdrop.setFillColor(sf::Color(0, 0, 0, 150)); // translucent black
    m_backdrop.setOutlineThickness(1.f);
    m_backdrop.setOutlineColor(sf::Color::White);
    m_backdrop.setPosition(l_screenPos);
}

void Textbox::Add(std::string_view l_message)
{
    m_messages.emplace_back(l_message);  // emplace_back converts implicitly but push_back can't
    if(m_messages.size() > m_numVisible)
        m_messages.erase(m_messages.begin());
}

void Textbox::SetLines(const std::vector<std::string>& lines)
{
    m_messages = lines;
    if (m_messages.size() > m_numVisible)
        m_messages.resize(m_numVisible);
}

void Textbox::Clear() { m_messages.clear(); }

void Textbox::Render(sf::RenderWindow& l_wind)
{
    std::string l_content;

    for(const auto& itr : m_messages)
        l_content.append(itr+'\n');

    if(l_content != "")
    {
        m_content.setString(l_content);
        l_wind.draw(m_backdrop);
        l_wind.draw(m_content);
    }
}