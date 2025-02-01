/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** NCursesDisplay
*/

#ifndef NCURSESDISPLAY_HPP_
    #define NCURSESDISPLAY_HPP_

    #include "../Core.hpp"
    #include "../IDisplay.hpp"
    #include "ncurses/WindowManager.hpp"
    #include <ncurses.h>
    #include <memory>

namespace Krell {
    class NCursesDisplay : public IDisplay {
        public:
            NCursesDisplay();
            ~NCursesDisplay() override;

            void init(Core *core) override;
            void cleanup() override;
            void refresh() override;
            void draw(const std::vector<std::shared_ptr<IModule>>& modules) override;
            void handleEvents(Core *core) override;

        private:
            bool _initialized;
            int _maxY;
            int _maxX;
            std::unique_ptr<WindowManager> _windowManager;
            WINDOW* _menuWin;
            std::vector<bool> _selectedModules;
            int _currentSelection;

            int calculateModuleHeight(const std::shared_ptr<IModule>& module);
            void drawModule(const std::shared_ptr<IModule>& module, WindowManager::ModuleWindow* win);
            void drawMenu(const std::vector<std::shared_ptr<IModule>>& modules);
    };
}

#endif
