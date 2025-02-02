/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** SFMLAxisGraph
*/

#ifndef SFMLAXISGRAPH_HPP_
#define SFMLAXISGRAPH_HPP_

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

namespace Krell {
    class SFMLAxisGraph {
    public:
        SFMLAxisGraph(const std::string& title = "");
        void setData(const std::vector<float>& data);
        void draw(sf::RenderWindow& window, const sf::Vector2f& position, const sf::Vector2f& size) const;

    private:
        std::string _title;
        std::vector<float> _data;
        sf::Font _font;
    };
}

#endif // SFMLAXISGRAPH_HPP_
