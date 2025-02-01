/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** ColorManager
*/

#include "../../../include/displays/ncurses/ColorManager.hpp"
#include <ncurses.h>

namespace Krell {
    void ColorManager::initialize() {
        init_pair(HEADER_PAIR, COLOR_GREEN, COLOR_BLACK);
        init_pair(NORMAL_PAIR, COLOR_WHITE, COLOR_BLACK);
        init_pair(HIGHLIGHT_PAIR, COLOR_BLACK, COLOR_WHITE);
        init_pair(BORDER_PAIR, COLOR_CYAN, COLOR_BLACK);
    }
}
