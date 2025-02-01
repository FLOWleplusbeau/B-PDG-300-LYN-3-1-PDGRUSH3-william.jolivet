/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** ChartDrawer
*/

#ifndef CHARTDRAWER_HPP_
    #define CHARTDRAWER_HPP_

    #include <ncurses.h>
    #include "IModule.hpp"
    #include <memory>

namespace Krell {
    class ChartDrawer {
        public:
            static const int CHART_HEIGHT = 10;
            static const int CHART_WIDTH = 50;
            static const int LEFT_MARGIN = 2;
            
            static void drawCharts(WINDOW* window, const std::shared_ptr<IModule>& module, int& currentY);
    };
}
#endif