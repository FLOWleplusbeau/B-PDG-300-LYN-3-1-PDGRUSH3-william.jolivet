/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** SFMLDisplay
*/

#ifndef SFMLDISPLAY_HPP_
    #define SFMLDISPLAY_HPP_

#include "../Core.hpp"
#include "../IDisplay.hpp"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Window.hpp>
#include <memory>

namespace Krell {
    class SFMLDisplay: public IDisplay {
        public:
            SFMLDisplay();
            ~SFMLDisplay() override;

            void init(Core *core) override;
            void cleanup() override;
            void refresh() override;
            void draw(const std::vector<std::shared_ptr<IModule>>& modules) override;
            void handleEvents(Core *core) override;

        private:
            bool _initialized;
            int _maxY;
            int _maxX;
            sf::RenderWindow* _window;
            std::vector<bool> _selectedModules;
            int _currentSelection;

            int calculateModuleHeight(const std::shared_ptr<IModule>& module);
            void drawMenu(const std::vector<std::shared_ptr<IModule>>& modules);
    };
}

#endif /* !SFMLDISPLAY_HPP_ */
