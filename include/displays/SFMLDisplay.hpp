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
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>

namespace Krell {
    class SFMLDisplay : public IDisplay {
        public:
            SFMLDisplay();
            ~SFMLDisplay() override;

            void init(Core *core) override;
            void cleanup() override;
            void refresh() override;
            void draw(const std::vector<std::shared_ptr<IModule>>& modules) override;
            void handleEvents(Core *core) override;

        private:
            static const int WINDOW_WIDTH = 1200;
            static const int WINDOW_HEIGHT = 800;
            static const int MODULE_MARGIN = 10;
            static const int MENU_WIDTH = 200;

            bool _initialized;
            std::unique_ptr<sf::RenderWindow> _window;
            sf::Font _font;
            std::vector<bool> _selectedModules;
            int _currentSelection;

            sf::RectangleShape _menuBackground;
            std::vector<sf::Text> _menuItems;
            
            struct ModuleView {
                sf::RectangleShape background;
                sf::Text title;
                std::vector<sf::Text> content;
                std::vector<std::function<void(sf::RenderWindow&)>> graphs;
            };
            std::vector<ModuleView> _moduleViews;

            void initializeWindow();
            void loadResources();
            void createMenu(const std::vector<std::shared_ptr<IModule>>& modules);
            void updateModuleViews(const std::vector<std::shared_ptr<IModule>>& modules);
            void updateMenuItems(const std::vector<std::shared_ptr<IModule>>& modules);
            void drawMenu();
            void drawModules();
            void handleMouseEvents(const sf::Event& event);
            void handleKeyboardEvents(const sf::Event& event, Core* core);
            
            int calculateModuleHeight(const std::shared_ptr<IModule>& module);
            void updateModuleLayout();
    };
}

#endif /* !SFMLDISPLAY_HPP_ */
