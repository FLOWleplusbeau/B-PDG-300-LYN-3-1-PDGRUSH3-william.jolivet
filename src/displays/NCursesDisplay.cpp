/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** NCursesDisplay
*/

#include "../../include/displays/NCursesDisplay.hpp"
#include <algorithm>
#include <cstring>

namespace Krell {
    enum ColorPairs {
        HEADER_PAIR = 1,
        NORMAL_PAIR = 2,
        HIGHLIGHT_PAIR = 3,
        BORDER_PAIR = 4
    };

    NCursesDisplay::NCursesDisplay()
        : _initialized(false), _maxY(0), _maxX(0), _isDragging(false) {}

    NCursesDisplay::~NCursesDisplay()
    {
        cleanup();
    }

    void NCursesDisplay::init()
    {
        if (this->_initialized) return;

        // Initialize ncurses
        initscr();
        start_color();
        cbreak();
        noecho();
        keypad(stdscr, TRUE);
        curs_set(0);
        mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);
        mouseinterval(0);

        // Get terminal size
        getmaxyx(stdscr, _maxY, _maxX);

        // Initialize colors
        initColors();

        keypad(stdscr, TRUE);

        this->_initialized = true;
        refresh();
        timeout(0);
    }

    void NCursesDisplay::cleanup()
    {
        if (!this->_initialized) return;

        // Cleanup all windows
        for (auto& [name, win] : this->_windows) {
            del_panel(win.panel);
            delwin(win.window);
        }
        this->_windows.clear();

        endwin();
        this->_initialized = false;
    }

    void NCursesDisplay::initColors() {
        init_pair(HEADER_PAIR, COLOR_GREEN, COLOR_BLACK);
        init_pair(NORMAL_PAIR, COLOR_WHITE, COLOR_BLACK);
        init_pair(HIGHLIGHT_PAIR, COLOR_BLACK, COLOR_WHITE);
        init_pair(BORDER_PAIR, COLOR_CYAN, COLOR_BLACK);
    }

    void NCursesDisplay::draw(const std::vector<std::shared_ptr<IModule>>& modules)
    {
        clear();

        int currentY = 0;
        for (const auto& module : modules) {
            auto moduleName = module->getName();

            // Create or update window for module
            if (this->_windows.find(moduleName) == this->_windows.end()) {
                int height = calculateModuleHeight(module);
                createModuleWindow(moduleName, currentY, height);
            }

            auto& win = this->_windows[moduleName];
            win.y = currentY;
            drawModule(module, win);

            currentY += win.height;
        }

        // Remove windows for modules that no longer exist
        for (auto it = this->_windows.begin(); it != this->_windows.end();) {
            bool found = false;
            for (const auto& module : modules) {
                if (it->first == module->getName()) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                destroyModuleWindow(it->first);
                it = this->_windows.erase(it);
            } else {
                ++it;
            }
        }

        updatePanelOrder();
    }

    void NCursesDisplay::drawModule(const std::shared_ptr<IModule>& module, ModuleWindow& win)
    {
        WINDOW* w = win.window;
        wclear(w);

        // Draw border and title
        drawBorder(w);
        wattron(w, COLOR_PAIR(HEADER_PAIR) | A_BOLD);
        mvwprintw(w, 0, 2, " %s ", module->getName().c_str());
        wattroff(w, COLOR_PAIR(HEADER_PAIR) | A_BOLD);

        // Draw module data
        wattron(w, COLOR_PAIR(NORMAL_PAIR));
        int y = 1;
        for (const auto& data : module->getRawData()) {
            mvwprintw(w, y++, 2, "%s", data.c_str());
        }
        wattroff(w, COLOR_PAIR(NORMAL_PAIR));

        this->drawCharts(module, w, y);

        wnoutrefresh(w);
    }

    void NCursesDisplay::drawCharts(const std::shared_ptr<IModule>& module, WINDOW *&w, int &y)
    {
        // Draw charts
        const int CHART_HEIGHT = 10; // Fixed height for charts
        const int CHART_WIDTH = 50;  // Fixed width for charts
        const int LEFT_MARGIN = 2;   // Left margin for the chart

        for (const auto& chart : module->getCharts()) {
            // Draw chart title
            wattron(w, COLOR_PAIR(NORMAL_PAIR) | A_BOLD);
            mvwprintw(w, y++, LEFT_MARGIN, "%s", chart.getTitle().c_str());
            wattroff(w, COLOR_PAIR(NORMAL_PAIR) | A_BOLD);

            const auto& data = chart.getData();
            if (data.empty()) continue;

            // Find max value for scaling
            float maxVal = *std::max_element(data.begin(), data.end());
            if (maxVal == 0) maxVal = 1; // Prevent division by zero

            // Draw chart
            for (int i = 0; i < CHART_HEIGHT; i++) {
                mvwprintw(w, y + i, LEFT_MARGIN, "|");
            }

            // Draw horizontal line at the bottom
            mvwprintw(w, y + CHART_HEIGHT - 1, LEFT_MARGIN, "+");
            for (int i = 0; i < CHART_WIDTH && i < static_cast<int>(data.size()); i++) {
                mvwprintw(w, y + CHART_HEIGHT - 1, LEFT_MARGIN + 1 + i, "-");
            }

            // Draw data points
            for (size_t i = 0; i < data.size() && i < static_cast<size_t>(CHART_WIDTH); i++) {
                float normalizedHeight = (data[i] / maxVal) * (CHART_HEIGHT - 2);
                int pointY = y + CHART_HEIGHT - 2 - static_cast<int>(normalizedHeight);

                // Ensure point is within bounds
                pointY = std::max(y, std::min(pointY, y + CHART_HEIGHT - 2));

                mvwaddch(w, pointY, LEFT_MARGIN + 1 + i, '*');

                // Draw vertical line below point
                for (int j = pointY + 1; j < y + CHART_HEIGHT - 1; j++) {
                    mvwaddch(w, j, LEFT_MARGIN + 1 + i, '|');
                }
            }

            y += CHART_HEIGHT + 1; // Move to next chart position
        }
    }

    void NCursesDisplay::handleEvents()
    {
        int ch = getch();
        if (ch == ERR) {
            refresh();
            return;
        }
        if (ch == KEY_MOUSE) {
            handleMouseEvent();
        } else {
            handleKeyboard();
        }
    }

    void NCursesDisplay::handleMouseEvent()
    {
        if (getmouse(&this->_mouseEvent) != OK) return;

        // Handle mouse events
        if (this->_mouseEvent.bstate & BUTTON1_PRESSED) {
            // Start dragging
            for (const auto& [name, win] : this->_windows) {
                if (this->_mouseEvent.y >= win.y &&this->_mouseEvent.y < win.y + win.height) {
                    this->_isDragging = true;
                    this->_draggedModule = name;
                    this->_dragStartY = this->_mouseEvent.y;
                    break;
                }
            }
        } else if (this->_mouseEvent.bstate & BUTTON1_RELEASED) {
            // Stop dragging and reorder
            if (this->_isDragging) {
                this->_isDragging = false;
                // Implement reordering logic here
            }
        }
    }

    void NCursesDisplay::handleKeyboard()
    {
        // Add keyboard handling if needed
    }

    void NCursesDisplay::refresh()
    {
        update_panels();
        doupdate();
    }

    void NCursesDisplay::createModuleWindow(const std::string& moduleName, int y, int height)
    {
        WINDOW* win = newwin(height, this->_maxX, y, 0);
        PANEL* panel = new_panel(win);

        this->_windows[moduleName] = {win, panel, y, height};
    }

    void NCursesDisplay::destroyModuleWindow(const std::string& moduleName)
    {
        auto it = this->_windows.find(moduleName);
        if (it != this->_windows.end()) {
            del_panel(it->second.panel);
            delwin(it->second.window);
            this->_windows.erase(it);
        }
    }

    int NCursesDisplay::calculateModuleHeight(const std::shared_ptr<IModule>& module)
    {
        int height = module->getRawData().size() + 2; // Data lines + border

        // Add space for charts
        const int CHART_HEIGHT = 10;
        for (const auto& chart : module->getCharts()) {
            (void)chart; // Unused
            height += CHART_HEIGHT + 2; // Chart height + title + spacing
        }

        return height;
    }

    void NCursesDisplay::updatePanelOrder()
    {
        for (const auto& [name, win] : this->_windows) {
            top_panel(win.panel);
        }
    }

    void NCursesDisplay::drawBorder(WINDOW* win)
    {
        wattron(win, COLOR_PAIR(BORDER_PAIR));
        box(win, 0, 0);
        wattroff(win, COLOR_PAIR(BORDER_PAIR));
    }
}
