/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** SFMLDisplay
*/

#include "../../include/displays/SFMLDisplay.hpp"
#include "../../include/displays/sfml/SFMLAxisGraph.hpp"
#include "../../include/displays/sfml/SFMLLineGraph.hpp"
#include <iostream>

namespace Krell {
    SFMLDisplay::SFMLDisplay()
        : _initialized(false),
          _currentSelection(0) {
    }

    SFMLDisplay::~SFMLDisplay() {
        cleanup();
    }

    void SFMLDisplay::init(Core *core) {
        if (this->_initialized) return;

        initializeWindow();
        loadResources();

        this->_selectedModules.resize(core->getActiveModules().size(), true);
        this->_moduleViews.resize(core->getActiveModules().size());

        this->_menuBackground.setSize(sf::Vector2f(MENU_WIDTH, WINDOW_HEIGHT));
        this->_menuBackground.setPosition(WINDOW_WIDTH - MENU_WIDTH, 0);
        this->_menuBackground.setFillColor(sf::Color(40, 44, 52));
        this->_menuBackground.setOutlineColor(sf::Color(60, 64, 72));
        this->_menuBackground.setOutlineThickness(2.f);

        updateMenuItems(core->getActiveModules());

        for (size_t i = 0; i < core->getActiveModules().size(); ++i) {
            if (_selectedModules[i]) {
                auto graphics = core->getActiveModules()[i]->getGraphics();
                for (const auto& graphic : graphics) {
                    SFMLLineGraph lineGraph(core->getActiveModules()[i]->getName());
                    lineGraph.setData(graphic->getData());
                    lineGraph.draw(*_window, sf::Vector2f(10, 10 + i * 150), sf::Vector2f(300, 100));

                    SFMLAxisGraph axisGraph(core->getActiveModules()[i]->getName());
                    axisGraph.setData(graphic->getData());
                    axisGraph.draw(*_window, sf::Vector2f(320, 10 + i * 150), sf::Vector2f(300, 100));
                }
            }
        }

        this->_initialized = true;
    }

    void SFMLDisplay::updateMenuItems(const std::vector<std::shared_ptr<IModule>>& modules) {
        this->_menuItems.clear();
        for (const auto& module : modules) {
            sf::Text menuItem;
            menuItem.setFont(this->_font);
            menuItem.setString(module->getName());
            menuItem.setCharacterSize(16);
            this->_menuItems.push_back(menuItem);
        }
    }

    void SFMLDisplay::initializeWindow() {
        sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
        this->_window = std::make_unique<sf::RenderWindow>(
            sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
            "System Monitor",
            sf::Style::Default
        );
        this->_window->setPosition(sf::Vector2i(
            (desktop.width - WINDOW_WIDTH) / 2,
            (desktop.height - WINDOW_HEIGHT) / 2
        ));
        this->_window->setFramerateLimit(60);
    }

    void SFMLDisplay::loadResources() {
        if (!this->_font.loadFromFile("resources/arial.ttf")) {
            std::cerr << "Failed to load font" << std::endl;
            throw std::runtime_error("Failed to load font");
        }
    }

    void SFMLDisplay::cleanup() {
        if (!this->_initialized) return;
        if (this->_window && this->_window->isOpen()) {
            this->_window->close();
        }
        this->_initialized = false;
    }

    void SFMLDisplay::refresh() {
    }

    void SFMLDisplay::draw(const std::vector<std::shared_ptr<IModule>>& modules) {
        if (!this->_window || !this->_window->isOpen()) return;

        this->_window->clear(sf::Color(30, 34, 42));

        if (this->_selectedModules.size() != modules.size()) {
            this->_selectedModules.resize(modules.size(), true);
            this->_moduleViews.resize(modules.size());
            updateMenuItems(modules);
        }

        updateModuleViews(modules);
        drawModules();
        drawMenu();

        this->_window->display();
    }

    void SFMLDisplay::updateModuleViews(const std::vector<std::shared_ptr<IModule>>& modules) {
        float currentY = MODULE_MARGIN;
        const float contentWidth = WINDOW_WIDTH - MENU_WIDTH - (MODULE_MARGIN * 2);

        this->_moduleViews.clear();
        for (size_t i = 0; i < modules.size(); ++i) {
            if (!this->_selectedModules[i]) continue;

            ModuleView moduleView;
            auto module = modules[i];

            moduleView.background.setSize(sf::Vector2f(contentWidth, calculateModuleHeight(module)));
            moduleView.background.setPosition(MODULE_MARGIN, currentY);
            moduleView.background.setFillColor(sf::Color(50, 54, 62));
            moduleView.background.setOutlineThickness(1.0f);
            moduleView.background.setOutlineColor(sf::Color(70, 74, 82));

            moduleView.title.setFont(_font);
            moduleView.title.setString(module->getName());
            moduleView.title.setCharacterSize(20);
            moduleView.title.setStyle(sf::Text::Bold);
            moduleView.title.setPosition(MODULE_MARGIN * 2, currentY + MODULE_MARGIN);
            moduleView.title.setFillColor(sf::Color(220, 223, 228));

            float contentY = currentY + MODULE_MARGIN * 2 + 24;
            for (const auto& line : module->getRawData()) {
                sf::Text text;
                text.setFont(_font);
                text.setString(line);
                text.setCharacterSize(16);
                text.setPosition(MODULE_MARGIN * 2 + 10, contentY);
                text.setFillColor(sf::Color(180, 183, 188));
                moduleView.content.push_back(text);
                contentY += 20;
            }

            auto graphics = module->getGraphics();
            for (const auto& graphic : graphics) {
                if (graphic == nullptr) continue;
                if (graphic->getType() == GraphType::AXIS) {
                    SFMLLineGraph lineGraph(module->getName());
                    lineGraph.setData(graphic->getData());
                    moduleView.graphs.push_back([=](sf::RenderWindow& window) {
                        lineGraph.draw(window, sf::Vector2f(MODULE_MARGIN * 2, contentY), sf::Vector2f(contentWidth - MODULE_MARGIN * 2, 100));
                    });
                    contentY += 110;
                } else if (graphic->getType() == GraphType::LINE) {
                    SFMLAxisGraph axisGraph(module->getName());
                    axisGraph.setData(graphic->getData());
                    moduleView.graphs.push_back([=](sf::RenderWindow& window) {
                        axisGraph.draw(window, sf::Vector2f(MODULE_MARGIN * 2, contentY), sf::Vector2f(contentWidth - MODULE_MARGIN * 2, 100));
                    });
                    contentY += 110;
                }
            }

            this->_moduleViews.push_back(moduleView);
            currentY += calculateModuleHeight(module) + MODULE_MARGIN;
        }
    }

    void SFMLDisplay::drawMenu() {
        this->_window->draw(this->_menuBackground);

        float menuItemY = MODULE_MARGIN;
        for (size_t i = 0; i < this->_menuItems.size(); ++i) {
            if (static_cast<int>(i) == this->_currentSelection) {
                sf::RectangleShape selector;
                selector.setSize(sf::Vector2f(MENU_WIDTH - 10, 25));
                selector.setPosition(WINDOW_WIDTH - MENU_WIDTH + 5, menuItemY - 2);
                selector.setFillColor(sf::Color(60, 64, 72));
                this->_window->draw(selector);
            }

            sf::RectangleShape checkbox;
            checkbox.setSize(sf::Vector2f(16, 16));
            checkbox.setPosition(WINDOW_WIDTH - MENU_WIDTH + MODULE_MARGIN, menuItemY + 2);
            checkbox.setFillColor(sf::Color(40, 44, 52));
            checkbox.setOutlineColor(sf::Color(100, 104, 112));
            checkbox.setOutlineThickness(1);
            this->_window->draw(checkbox);

            if (_selectedModules[i]) {
                sf::RectangleShape check;
                check.setSize(sf::Vector2f(10, 10));
                check.setPosition(WINDOW_WIDTH - MENU_WIDTH + MODULE_MARGIN + 3, menuItemY + 5);
                check.setFillColor(sf::Color(100, 200, 100));
                this->_window->draw(check);
            }

            sf::Text menuItem = this->_menuItems[i];
            menuItem.setPosition(WINDOW_WIDTH - MENU_WIDTH + MODULE_MARGIN + 25, menuItemY);
            menuItem.setFillColor(static_cast<int>(i) == this->_currentSelection ? 
                sf::Color(220, 223, 228) : sf::Color(180, 183, 188));
            this->_window->draw(menuItem);

            menuItemY += 30;
        }
    }

    void SFMLDisplay::drawModules() {
        for (const auto& moduleView : this->_moduleViews) {
            this->_window->draw(moduleView.background);
            this->_window->draw(moduleView.title);
            for (const auto& content : moduleView.content) {
                this->_window->draw(content);
            }
            for (const auto& drawGraph : moduleView.graphs) {
                drawGraph(*this->_window);
            }
        }
    }

    void SFMLDisplay::handleEvents(Core *core) {
        if (!this->_window) return;

        sf::Event event;
        while (this->_window->pollEvent(event)) {
            switch (event.type) {
                case sf::Event::Closed:
                    cleanup();
                    exit(0);
                    break;
                case sf::Event::KeyPressed:
                    handleKeyboardEvents(event, core);
                    break;
                case sf::Event::MouseButtonPressed:
                    handleMouseEvents(event);
                    break;
                default:
                    break;
            }
        }
    }

    void SFMLDisplay::handleKeyboardEvents(const sf::Event& event, Core* core) {
        (void)core;
        
        switch (event.key.code) {
            case sf::Keyboard::Escape:
                cleanup();
                exit(0);
                break;
            case sf::Keyboard::Up:
                this->_currentSelection = (this->_currentSelection - 1 + this->_selectedModules.size()) % this->_selectedModules.size();
                break;
            case sf::Keyboard::Down:
                this->_currentSelection = (this->_currentSelection + 1) % this->_selectedModules.size();
                break;
            case sf::Keyboard::Return:
                this->_selectedModules[this->_currentSelection] = !this->_selectedModules[this->_currentSelection];
                break;
            default:
                break;
        }
    }

    void SFMLDisplay::handleMouseEvents(const sf::Event& event) {
        if (event.mouseButton.x >= WINDOW_WIDTH - MENU_WIDTH) {
            int clickedItem = (event.mouseButton.y - MODULE_MARGIN) / 30;
            if (clickedItem >= 0 && clickedItem < static_cast<int>(this->_selectedModules.size())) {
                this->_selectedModules[clickedItem] = !this->_selectedModules[clickedItem];
            }
        }
    }

    int SFMLDisplay::calculateModuleHeight(const std::shared_ptr<IModule>& module) {
        int height = (module->getRawData().size() * 20) + (MODULE_MARGIN * 3) + 24;
        auto graphics = module->getGraphics();
        height += graphics.size() * 110;
        return height;
    }
}
