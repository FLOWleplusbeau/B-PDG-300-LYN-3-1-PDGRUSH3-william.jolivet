/*
** EPITECH PROJECT, 2025
** rush-03 [Dev Container: C++ Container @ desktop-linux]
** File description:
** LineGraph
*/

#include "displays/ncurses/LineGraph.hpp"

namespace Krell {
    LineGraph::LineGraph(const std::string& title) : AGraphics(GraphType::LINE) {
        this->title = title;
    }

    void LineGraph::draw(WINDOW* window, int& currentY) const {
        drawTitle(window, currentY);
        
        if (data.empty()) return;

        float currentValue = data.back();
        int filledWidth = static_cast<int>((currentValue / 100.0f) * WIDTH);

        mvwprintw(window, currentY, MARGIN, "[");
        
        for (int i = 0; i < WIDTH; i++) {
            if (i < filledWidth) {
                int colorPair = (currentValue < 60.0f) ? 1 : 
                            (currentValue < 80.0f) ? 3 : 4;
                wattron(window, COLOR_PAIR(colorPair));
                waddch(window, '|');
                wattroff(window, COLOR_PAIR(colorPair));
            } else {
                waddch(window, ' ');
            }
        }
        
        mvwprintw(window, currentY, MARGIN + WIDTH + 1, "]");
        currentY += 2;
    }

    void LineGraph::drawTitle(WINDOW* window, int& currentY) const {
        wattron(window, COLOR_PAIR(2) | A_BOLD);
        mvwprintw(window, currentY++, MARGIN, "%s", title.c_str());
        wattroff(window, COLOR_PAIR(2) | A_BOLD);
    }
}