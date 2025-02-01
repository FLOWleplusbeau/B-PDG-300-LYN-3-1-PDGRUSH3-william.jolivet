/*
** EPITECH PROJECT, 2025
** rush-03 [Dev Container: C++ Container @ desktop-linux]
** File description:
** IGraphics
*/

#ifndef IGRAPHICS_HPP_
    #define IGRAPHICS_HPP_
    #include <vector>
    #include <string>
    #include <algorithm>
    #include <ncurses.h>

namespace Krell {
    class IGraphics {
    protected:
        std::string title;
        std::vector<float> data;
        static constexpr int MARGIN = 2;
        static constexpr int WIDTH = 50;

    public:
        virtual ~IGraphics() = default;
        virtual void draw(WINDOW* window, int& currentY) const = 0;
        
        void setTitle(const std::string& title) { this->title = title; }
        void updateData(const std::vector<float>& newData) { this->data = newData; }

    protected:
        void drawTitle(WINDOW* window, int& currentY) const {
            wattron(window, COLOR_PAIR(2) | A_BOLD);
            mvwprintw(window, currentY++, MARGIN, "%s", title.c_str());
            wattroff(window, COLOR_PAIR(2) | A_BOLD);
        }
};
}

#endif /* !IGRAPHICS_HPP_ */
