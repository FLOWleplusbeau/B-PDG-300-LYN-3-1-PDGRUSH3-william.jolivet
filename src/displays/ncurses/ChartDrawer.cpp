/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** ChartDrawer
*/

#include "../../../include/displays/ncurses/ChartDrawer.hpp"
#include <algorithm>

namespace Krell {
    void ChartDrawer::drawCharts(WINDOW* window, const std::shared_ptr<IModule>& module, int& currentY) {
        for (const auto& chart : module->getCharts()) {
            // Draw chart title
            wattron(window, COLOR_PAIR(2) | A_BOLD);
            mvwprintw(window, currentY++, LEFT_MARGIN, "%s", chart.getTitle().c_str());
            wattroff(window, COLOR_PAIR(2) | A_BOLD);

            const auto& data = chart.getData();
            if (data.empty()) continue;

            float maxVal = *std::max_element(data.begin(), data.end());
            if (maxVal == 0) maxVal = 1;

            for (int i = 0; i < CHART_HEIGHT; i++) {
                mvwprintw(window, currentY + i, LEFT_MARGIN, "|");
            }

            mvwprintw(window, currentY + CHART_HEIGHT - 1, LEFT_MARGIN, "+");
            for (int i = 0; i < CHART_WIDTH && i < static_cast<int>(data.size()); i++) {
                mvwprintw(window, currentY + CHART_HEIGHT - 1, LEFT_MARGIN + 1 + i, "-");
            }

            for (size_t i = 0; i < data.size() && i < static_cast<size_t>(CHART_WIDTH); i++) {
                float normalizedHeight = (data[i] / maxVal) * (CHART_HEIGHT - 2);
                int pointY = currentY + CHART_HEIGHT - 2 - static_cast<int>(normalizedHeight);
                pointY = std::max(currentY, std::min(pointY, currentY + CHART_HEIGHT - 2));

                mvwaddch(window, pointY, LEFT_MARGIN + 1 + i, '*');

                for (int j = pointY + 1; j < currentY + CHART_HEIGHT - 1; j++) {
                    mvwaddch(window, j, LEFT_MARGIN + 1 + i, '|');
                }
            }

            currentY += CHART_HEIGHT + 1;
        }
    }
}
