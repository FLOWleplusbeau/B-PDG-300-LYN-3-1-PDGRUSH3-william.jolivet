/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** SFMLDisplay
*/

#include "../../include/displays/SFMLDisplay.hpp"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/System/String.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/Window.hpp>
#include <SFML/Window/Event.hpp>

Krell::SFMLDisplay::SFMLDisplay(): _initialized(false), _window(nullptr)
{
}

Krell::SFMLDisplay::~SFMLDisplay()
{
    if (this->_window != nullptr)
        delete this->_window;
}

void Krell::SFMLDisplay::init(Core *)
{
    this->_window = new sf::RenderWindow();
    this->_window->create(sf::VideoMode({800, 600}), "MyGKrellm");
    this->_initialized = true;
}

void Krell::SFMLDisplay::draw(const std::vector<std::shared_ptr<IModule>>&)
{
    if (this->_window == nullptr)
        return;
    this->_window->clear();
}


void Krell::SFMLDisplay::handleEvents(Core *core)
{
    if (this->_window == nullptr)
        return;
    sf::Event event;
    while (this->_window->pollEvent(event))
    {
        if (event.type == sf::Event::Closed) {
            this->_window->close();
            core->stop();
        }
    }
}

void Krell::SFMLDisplay::cleanup()
{
}

void Krell::SFMLDisplay::refresh()
{
}
