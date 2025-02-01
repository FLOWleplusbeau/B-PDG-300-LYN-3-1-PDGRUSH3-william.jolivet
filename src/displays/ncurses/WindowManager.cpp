/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** WindowManager
*/

#include "../../../include/displays/ncurses/WindowManager.hpp"

namespace Krell {
    WindowManager::WindowManager() = default;

    WindowManager::~WindowManager() {
        clear();
    }

    void WindowManager::createWindow(const std::string& name, int y, int height, int width) {
        WINDOW* win = newwin(height, width, y, 0);
        PANEL* panel = new_panel(win);
        this->_windows[name] = {win, panel, y, height};
    }

    void WindowManager::destroyWindow(const std::string& name) {
        auto it = this->_windows.find(name);
        if (it != this->_windows.end()) {
            del_panel(it->second.panel);
            delwin(it->second.window);
            this->_windows.erase(it);
        }
    }

    WindowManager::ModuleWindow* WindowManager::getWindow(const std::string& name) {
        auto it = this->_windows.find(name);
        return it != this->_windows.end() ? &it->second : nullptr;
    }

    void WindowManager::updateWindow(const std::string& name, int y) {
        auto it = this->_windows.find(name);
        if (it != this->_windows.end()) {
            it->second.y = y;
            move_panel(it->second.panel, y, 0);
        }
    }

    void WindowManager::clear() {
        for (auto& [name, win] : this->_windows) {
            del_panel(win.panel);
            delwin(win.window);
        }
        this->_windows.clear();
    }

    WindowManager::Iterator WindowManager::begin() {
        return this->_windows.begin();
    }
    WindowManager::Iterator WindowManager::end() {
        return this->_windows.end();
    }

    WindowManager::ConstIterator WindowManager::begin() const {
        return this->_windows.begin();
    }

    WindowManager::ConstIterator WindowManager::end() const {
        return this->_windows.end();
    }

    void WindowManager::removeWindow(const std::string & string) {
        auto it = this->_windows.find(string);
        if (it != this->_windows.end()) {
            del_panel(it->second.panel);
            delwin(it->second.window);
            this->_windows.erase(it);
        }
    }
}
