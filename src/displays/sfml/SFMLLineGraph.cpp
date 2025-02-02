/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** SFMLLineGraph
*/

#include "../../../include/displays/sfml/SFMLLineGraph.hpp"

namespace Krell {
    SFMLLineGraph::SFMLLineGraph(const std::string& title)
        : _title(title) {
        if (!_font.loadFromFile("resources/arial.ttf")) {
            throw std::runtime_error("Failed to load font");
        }
    }

    void SFMLLineGraph::setData(const std::vector<float>& data) {
        _data = data;
    }

    void SFMLLineGraph::draw(sf::RenderWindow& window, const sf::Vector2f& position, const sf::Vector2f& size) const {
        if (_data.empty()) return;

        sf::RectangleShape background(size);
        background.setPosition(position);
        background.setFillColor(sf::Color(50, 54, 62));
        window.draw(background);

        sf::Text title(_title, _font, 16);
        title.setPosition(position.x + 5, position.y + 5);
        title.setFillColor(sf::Color::White);
        window.draw(title);

        float maxValue = *std::max_element(_data.begin(), _data.end());
        float scaleX = size.x / static_cast<float>(_data.size());
        float scaleY = size.y / maxValue;

        sf::VertexArray lines(sf::LinesStrip, _data.size());
        for (size_t i = 0; i < _data.size(); ++i) {
            lines[i].position = sf::Vector2f(position.x + i * scaleX, position.y + size.y - _data[i] * scaleY);
            lines[i].color = sf::Color::Green;
        }
        window.draw(lines);
    }
}
