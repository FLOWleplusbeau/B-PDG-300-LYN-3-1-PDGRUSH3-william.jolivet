/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** SFMLAxisGraph
*/

#include "../../../include/displays/sfml/SFMLAxisGraph.hpp"

namespace Krell {
    SFMLAxisGraph::SFMLAxisGraph(const std::string& title)
        : _title(title) {
        if (!_font.loadFromFile("resources/arial.ttf")) {
            throw std::runtime_error("Failed to load font");
        }
    }

    void SFMLAxisGraph::setData(const std::vector<float>& data) {
        _data = data;
    }

    void SFMLAxisGraph::draw(sf::RenderWindow& window, const sf::Vector2f& position, const sf::Vector2f& size) const {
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

        for (size_t i = 0; i < _data.size(); ++i) {
            float barHeight = _data[i] * scaleY;
            sf::RectangleShape bar(sf::Vector2f(scaleX - 2, barHeight));
            bar.setPosition(position.x + i * scaleX, position.y + size.y - barHeight);
            bar.setFillColor(sf::Color::Green);
            window.draw(bar);
        }
    }
}
