/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** NCursesDisplay
*/


#include "../../include/displays/ncurses/ColorManager.hpp"
#include "../../include/displays/ncurses/WindowManager.hpp"
#include "../../include/displays/NCursesDisplay.hpp"
#include "../../include/modules/RAMModule.hpp"
#include "IModule.hpp"
#include "displays/ncurses/AxisGraph.hpp"
#include "displays/ncurses/LineGraph.hpp"
#include <iostream>


namespace Krell {
    NCursesDisplay::NCursesDisplay()
        : _initialized(false), _maxY(0), _maxX(0),
        _windowManager(std::make_unique<WindowManager>()),
        _menuWin(nullptr), _currentSelection(0) {
    }

    NCursesDisplay::~NCursesDisplay() {
        cleanup();
    }

    void NCursesDisplay::init(Core *core) {
        if (this->_initialized) return;

        initscr();
        start_color();
        cbreak();
        noecho();
        keypad(stdscr, TRUE);
        curs_set(0);

        getmaxyx(stdscr, this->_maxY, this->_maxX);
        ColorManager::initialize();

        this->_menuWin = newwin(this->_maxY, 40, 0, this->_maxX - 40);
        this->_initialized = true;

        this->_selectedModules.resize(core->getActiveModules().size(), true);
        refresh();
        timeout(0);
    }

    void NCursesDisplay::cleanup() {
        if (!this->_initialized) return;
        this->_windowManager->clear();
        delwin(this->_menuWin);
        endwin();
        this->_initialized = false;
    }

    void NCursesDisplay::refresh() {
        update_panels();
        doupdate();
    }

    void NCursesDisplay::draw(const std::vector<std::shared_ptr<IModule>>& modules) {
        int currentY = 0;
        std::vector<std::string> activeModuleNames;
        for (size_t i = 0; i < modules.size(); ++i) {
            if (_selectedModules[i]) {
                auto moduleName = modules[i]->getName();
                int height = calculateModuleHeight(modules[i]);

                if (height > _maxY) {
                    height = _maxY;
                }

                auto* win = this->_windowManager->getWindow(moduleName);
                if (!win) {
                    this->_windowManager->createWindow(moduleName, currentY, height, this->_maxX - 40);
                    win = this->_windowManager->getWindow(moduleName);
                }

                this->_windowManager->updateWindow(moduleName, currentY);
                drawModule(modules[i], win);
                currentY += height;
                activeModuleNames.push_back(moduleName);
            } else {
                this->_windowManager->removeWindow(modules[i]->getName());
            }
        }
        drawMenu(modules);
    }

    void NCursesDisplay::drawModule(const std::shared_ptr<IModule>& module, WindowManager::ModuleWindow* win) {
        if (!win) return;

        WINDOW* w = win->window;
        wclear(w);

        wattron(w, COLOR_PAIR(ColorManager::BORDER_PAIR));
        box(w, 0, 0);
        wattroff(w, COLOR_PAIR(ColorManager::BORDER_PAIR));

        wattron(w, COLOR_PAIR(ColorManager::HEADER_PAIR) | A_BOLD);
        mvwprintw(w, 0, 2, " %s ", module->getName().c_str());
        wattroff(w, COLOR_PAIR(ColorManager::HEADER_PAIR) | A_BOLD);

        wattron(w, COLOR_PAIR(ColorManager::NORMAL_PAIR));
        int y = 1;
        for (const auto& data : module->getRawData()) {
            if (y >= win->height - 1) break;
            mvwprintw(w, y++, 2, "%s", data.c_str());
        }
        wattroff(w, COLOR_PAIR(ColorManager::NORMAL_PAIR));

        if (y < win->height - 1) {
            ChartDrawer::drawCharts(w, module, y);
        }
        wnoutrefresh(w);
    }


    void NCursesDisplay::drawMenu(const std::vector<std::shared_ptr<IModule>>& modules) {
        wclear(this->_menuWin);
        wattron(this->_menuWin, COLOR_PAIR(ColorManager::BORDER_PAIR));
        box(this->_menuWin, 0, 0);
        wattroff(this->_menuWin, COLOR_PAIR(ColorManager::BORDER_PAIR));

        for (int i = 0; i < static_cast<int>(modules.size()); ++i) {
            if (i == _currentSelection) {
                wattron(this->_menuWin, A_REVERSE);
            }
            mvwprintw(this->_menuWin, i + 1, 1, "[%c] %s", _selectedModules[i] ? 'X' : 'O', modules[i]->getName().c_str());
            if (i == _currentSelection) {
                wattroff(this->_menuWin, A_REVERSE);
            }
        }

        wnoutrefresh(this->_menuWin);
    }

    void NCursesDisplay::handleEvents(Core *core) {
        switch (getch()) {
            case 'q':
                cleanup();
                exit(0);
            case KEY_UP:
                _currentSelection = (_currentSelection - 1 + _selectedModules.size()) % _selectedModules.size();
                break;
            case KEY_DOWN:
                _currentSelection = (_currentSelection + 1) % _selectedModules.size();
                break;
            case '\n':
                _selectedModules[_currentSelection] = !_selectedModules[_currentSelection];
                this->draw(core->getActiveModules());
                break;
        }
    }

    int NCursesDisplay::calculateModuleHeight(const std::shared_ptr<IModule>& module) {
        int height = module->getRawData().size() + 2;
        
        for (const auto& graph : module->getGraphics()) {
            if (auto axisGraph = std::dynamic_pointer_cast<AxisGraph>(graph)) {
                height += AxisGraph::getHeight() + 1;
            }
            if (auto lineGraph = std::dynamic_pointer_cast<LineGraph>(graph)) {
                height += LineGraph::getHeight() + 1;
            }
        }
        return height;
    }
}
