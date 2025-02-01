/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** WindowManager
*/

#ifndef WINDOWMANAGER_HPP_
    #define WINDOWMANAGER_HPP_

    #include <ncurses.h>
    #include <panel.h>
    #include <map>
    #include <string>

namespace Krell {
    class WindowManager {
        public:
            struct ModuleWindow {
                WINDOW* window;
                PANEL* panel;
                int y;
                int height;
            };

            WindowManager();
            ~WindowManager();

            void createWindow(const std::string& name, int y, int height, int width);
            void destroyWindow(const std::string& name);
            ModuleWindow* getWindow(const std::string& name);
            void updateWindow(const std::string& name, int y);
            void clear();
            
            using Iterator = std::map<std::string, ModuleWindow>::iterator;
            using ConstIterator = std::map<std::string, ModuleWindow>::const_iterator;

            Iterator begin() { return _windows.begin(); }
            Iterator end() { return _windows.end(); }
            ConstIterator begin() const { return _windows.begin(); }
            ConstIterator end() const { return _windows.end(); }

        private:
            std::map<std::string, ModuleWindow> _windows;
    };
}
#endif
