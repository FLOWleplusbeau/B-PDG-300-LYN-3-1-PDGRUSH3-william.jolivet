/*
** EPITECH PROJECT, 2025
** rush-03 [Dev Container: C++ Container @ desktop-linux]
** File description:
** AxisGraph
*/

#include "../../../include/displays/ncurses/AxisGraph.hpp"
#include <algorithm>

namespace Krell {
    AxisGraph::AxisGraph(const std::string& title) : AGraphics(GraphType::AXIS) {
        this->title = title;
    }

    void AxisGraph::draw(WINDOW* window, int& currentY) const {
        drawTitle(window, currentY);

        if (data.empty()) return;

        float maxVal = *std::max_element(data.begin(), data.end());
        if (maxVal == 0) maxVal = 1;

        for (int i = 0; i < HEIGHT; i++) {
            mvwprintw(window, currentY + i, MARGIN, "|");
        }

        mvwprintw(window, currentY + HEIGHT - 1, MARGIN, "+");
        for (int i = 0; i < WIDTH; i++) {
            mvwprintw(window, currentY + HEIGHT - 1, MARGIN + 1 + i, "-");
        }

        for (size_t i = 0; i < data.size() && i < static_cast<size_t>(WIDTH); i++) {
            float normalizedHeight = (data[i] / maxVal) * (HEIGHT - 2);
            int pointY = currentY + HEIGHT - 2 - static_cast<int>(normalizedHeight);
            pointY = std::max(currentY, std::min(pointY, currentY + HEIGHT - 2));

            mvwaddch(window, pointY, MARGIN + 1 + i, '*');

            for (int j = pointY + 1; j < currentY + HEIGHT - 1; j++) {
                mvwaddch(window, j, MARGIN + 1 + i, '|');
            }
        }

        currentY += HEIGHT + 1;
    }

    void AxisGraph::drawTitle(WINDOW* window, int& currentY) const {
        wattron(window, COLOR_PAIR(2) | A_BOLD);
        mvwprintw(window, currentY++, MARGIN, "%s", title.c_str());
        wattroff(window, COLOR_PAIR(2) | A_BOLD);
    }
}
