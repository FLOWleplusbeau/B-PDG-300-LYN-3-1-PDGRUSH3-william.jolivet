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

namespace Krell {
    NCursesDisplay::NCursesDisplay()
        : _initialized(false), _maxY(0), _maxX(0),
          _windowManager(std::make_unique<WindowManager>()) {}

    NCursesDisplay::~NCursesDisplay() {
        cleanup();
    }

    void NCursesDisplay::init() {
        if (this->_initialized) return;

        initscr();
        start_color();
        cbreak();
        noecho();
        keypad(stdscr, TRUE);
        curs_set(0);

        getmaxyx(stdscr, this->_maxY, this->_maxX);
        ColorManager::initialize();

        this->_initialized = true;
        refresh();
        timeout(0);
    }

    void NCursesDisplay::cleanup() {
        if (!this->_initialized) return;
        this->_windowManager->clear();
        endwin();
        this->_initialized = false;
    }

    void NCursesDisplay::refresh() {
        update_panels();
        doupdate();
    }

    void NCursesDisplay::draw(const std::vector<std::shared_ptr<IModule>>& modules) {
        clear();
        int currentY = 0;

        for (const auto& module : modules) {
            auto moduleName = module->getName();
            int height = calculateModuleHeight(module);

            auto* win = this->_windowManager->getWindow(moduleName);
            if (!win) {
                this->_windowManager->createWindow(moduleName, currentY, height, this->_maxX);
                win = this->_windowManager->getWindow(moduleName);
            }

            this->_windowManager->updateWindow(moduleName, currentY);
            drawModule(module, win);
            currentY += height;
        }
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
            mvwprintw(w, y++, 2, "%s", data.c_str());
        }
        wattroff(w, COLOR_PAIR(ColorManager::NORMAL_PAIR));
        for (const auto& graph : module->getGraphics()) {
            graph->draw(w, y);
        }

        wnoutrefresh(w);
    }
    void NCursesDisplay::handleEvents() {
        int ch = getch();
        if (ch == 'q') {
            cleanup();
            exit(0);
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
