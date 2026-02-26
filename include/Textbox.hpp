#pragma once

#include <vector>
#include <string>
#include <SFML/Graphics.hpp>

class Textbox
{
    private:
        std::vector<std::string> m_messages;
        std::size_t m_numVisible;

        sf::RectangleShape m_backdrop;
        sf::Font m_font;
        sf::Text m_content = sf::Text(m_font, "", 9);

    public:
        Textbox();
        Textbox(int l_visible, int l_charSize, int l_width, sf::Vector2f l_screenPos);
        ~Textbox();

        void Setup(int l_visible, int l_charSize, int l_width, sf::Vector2f l_screenPos);
        void Add(std::string_view l_message);
        void SetLines(const std::vector<std::string>& lines);
        void Clear();

        void Render(sf::RenderWindow& l_wind);
};