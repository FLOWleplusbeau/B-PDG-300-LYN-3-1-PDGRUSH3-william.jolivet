#include "../../include/displays/SFMLDisplay.hpp"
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
        if (_initialized) return;

        initializeWindow();
        loadResources();
        
        _selectedModules.resize(core->getActiveModules().size(), true);
        _moduleViews.resize(core->getActiveModules().size());
        
        // Initialize menu background
        _menuBackground.setSize(sf::Vector2f(MENU_WIDTH, WINDOW_HEIGHT));
        _menuBackground.setPosition(WINDOW_WIDTH - MENU_WIDTH, 0);
        _menuBackground.setFillColor(sf::Color(50, 50, 50));

        // Initialize menu items
        _menuItems.clear();
        for (const auto& module : core->getActiveModules()) {
            sf::Text menuItem;
            menuItem.setFont(_font);
            menuItem.setString(module->getName());
            menuItem.setCharacterSize(16);
            _menuItems.push_back(menuItem);
        }

        _initialized = true;
    }

    void SFMLDisplay::initializeWindow() {
        _window = std::make_unique<sf::RenderWindow>(
            sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
            "System Monitor",
            sf::Style::Default
        );
        _window->setFramerateLimit(60);
    }

    void SFMLDisplay::loadResources() {
        if (!_font.loadFromFile("resources/arial.ttf")) {
            std::cerr << "Failed to load font" << std::endl;
            throw std::runtime_error("Failed to load font");
        }
    }

    void SFMLDisplay::cleanup() {
        if (!_initialized) return;
        if (_window && _window->isOpen()) {
            _window->close();
        }
        _initialized = false;
    }

    void SFMLDisplay::refresh() {
        // Nothing to do here as SFML handles refreshing in draw()
    }

    void SFMLDisplay::draw(const std::vector<std::shared_ptr<IModule>>& modules) {
        if (!_window || !_window->isOpen()) return;

        _window->clear(sf::Color(30, 30, 30));  // Dark gray background

        updateModuleViews(modules);
        drawModules();
        drawMenu();

        _window->display();
    }

    void SFMLDisplay::updateModuleViews(const std::vector<std::shared_ptr<IModule>>& modules) {
        float currentY = MODULE_MARGIN;
        const float contentWidth = WINDOW_WIDTH - MENU_WIDTH - (MODULE_MARGIN * 2);

        for (size_t i = 0; i < modules.size(); ++i) {
            if (!_selectedModules[i]) continue;

            ModuleView moduleView;
            auto module = modules[i];

            // Set up background
            moduleView.background.setSize(sf::Vector2f(contentWidth, calculateModuleHeight(module)));
            moduleView.background.setPosition(MODULE_MARGIN, currentY);
            moduleView.background.setFillColor(sf::Color(60, 60, 60));
            moduleView.background.setOutlineThickness(1.0f);
            moduleView.background.setOutlineColor(sf::Color(100, 100, 100));

            // Set up title
            moduleView.title.setFont(_font);
            moduleView.title.setString(module->getName());
            moduleView.title.setCharacterSize(20);
            moduleView.title.setPosition(MODULE_MARGIN * 2, currentY + MODULE_MARGIN);
            moduleView.title.setFillColor(sf::Color::White);

            // Set up content
            float contentY = currentY + MODULE_MARGIN * 2 + 24;
            for (const auto& line : module->getRawData()) {
                sf::Text text;
                text.setFont(_font);
                text.setString(line);
                text.setCharacterSize(16);
                text.setPosition(MODULE_MARGIN * 2, contentY);
                text.setFillColor(sf::Color(200, 200, 200));
                moduleView.content.push_back(text);
                contentY += 20;
            }

            _moduleViews[i] = moduleView;
            currentY += calculateModuleHeight(module) + MODULE_MARGIN;
        }
    }

    void SFMLDisplay::drawMenu() {
        // Draw menu background
        _window->draw(_menuBackground);

        float menuItemY = MODULE_MARGIN;
        for (size_t i = 0; i < _menuItems.size(); ++i) {
            sf::Text menuItem = _menuItems[i];  // Create a copy to modify
            std::string displayText = (_selectedModules[i] ? "[X] " : "[ ] ") + menuItem.getString().toAnsiString();
            
            menuItem.setString(displayText);
            menuItem.setPosition(WINDOW_WIDTH - MENU_WIDTH + MODULE_MARGIN, menuItemY);
            
            if (static_cast<int>(i) == _currentSelection) {
                menuItem.setFillColor(sf::Color::Yellow);
            } else {
                menuItem.setFillColor(sf::Color::White);
            }
            
            _window->draw(menuItem);
            menuItemY += 30;
        }
    }

    void SFMLDisplay::drawModules() {
        for (const auto& moduleView : _moduleViews) {
            _window->draw(moduleView.background);
            _window->draw(moduleView.title);
            for (const auto& content : moduleView.content) {
                _window->draw(content);
            }
        }
    }

void SFMLDisplay::handleEvents(Core *core) {
    if (!_window) return;

    sf::Event event;
    while (_window->pollEvent(event)) {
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
                break; // Handle other events if needed
        }
    }
}

void SFMLDisplay::handleKeyboardEvents(const sf::Event& event, Core* core) {
    (void)core; // Suppress unused parameter warning
    
    switch (event.key.code) {
            case sf::Keyboard::Escape:
                cleanup();
                exit(0);
                break;
            case sf::Keyboard::Up:
                _currentSelection = (_currentSelection - 1 + _selectedModules.size()) % _selectedModules.size();
                break;
            case sf::Keyboard::Down:
                _currentSelection = (_currentSelection + 1) % _selectedModules.size();
                break;
            case sf::Keyboard::Return:
                _selectedModules[_currentSelection] = !_selectedModules[_currentSelection];
                break;
            default:
                break; // Handle other keys if needed
    }
}

    void SFMLDisplay::handleMouseEvents(const sf::Event& event) {
        if (event.mouseButton.x >= WINDOW_WIDTH - MENU_WIDTH) {
            int clickedItem = (event.mouseButton.y - MODULE_MARGIN) / 30;
            if (clickedItem >= 0 && clickedItem < static_cast<int>(_selectedModules.size())) {
                _selectedModules[clickedItem] = !_selectedModules[clickedItem];
            }
        }
    }

    int SFMLDisplay::calculateModuleHeight(const std::shared_ptr<IModule>& module) {
        return (module->getRawData().size() * 20) + (MODULE_MARGIN * 3) + 24;
    }
}
