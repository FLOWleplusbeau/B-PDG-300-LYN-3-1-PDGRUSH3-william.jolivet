/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** NCursesDisplay
*/

#ifndef NCURSESDISPLAY_HPP_
    #define NCURSESDISPLAY_HPP_

    #include "../IDisplay.hpp"
    #include <ncurses.h>
    #include <panel.h>
    #include <memory>
    #include <vector>
    #include <map>

namespace Krell {
    class NCursesDisplay : public IDisplay {
        public:
            NCursesDisplay();
            ~NCursesDisplay() override;

            void init() override;
            void cleanup() override;
            void refresh() override;
            void draw(const std::vector<std::shared_ptr<IModule>>& modules) override;
            void handleEvents() override;

        private:
            struct ModuleWindow {
                WINDOW* window;
                PANEL* panel;
                int y;
                int height;
            };

            bool _initialized;
            int _maxY;
            int _maxX;
            std::map<std::string, ModuleWindow> _windows;

            // Mouse handling
            MEVENT _mouseEvent;
            bool _isDragging;
            std::string _draggedModule;
            int _dragStartY;

            // Colors
            void initColors();
            void createModuleWindow(const std::string& moduleName, int y, int height);
            void destroyModuleWindow(const std::string& moduleName);
            void resizeWindows();
            void drawBorder(WINDOW* win);
            void drawModule(const std::shared_ptr<IModule>& module, ModuleWindow& win);
            void handleMouseEvent();
            void handleKeyboard();
            int calculateModuleHeight(const std::shared_ptr<IModule>& module);
            void updatePanelOrder();
            void drawCharts(const std::shared_ptr<IModule>& module, WINDOW *&w, int &y);
    };
}

#endif /* !NCURSESDISPLAY_HPP_ */
