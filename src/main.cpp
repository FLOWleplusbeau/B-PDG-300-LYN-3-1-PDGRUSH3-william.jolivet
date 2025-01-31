/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** main
*/

#include "../include/TimeModule.hpp"
#include "../include/SystemInfoModule.hpp"
#include <ncurses.h>
#include <string>
#include <sstream>

int main() {
    initscr();
    cbreak();
    noecho();
    curs_set(0);

    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_GREEN, COLOR_BLACK);
        init_pair(2, COLOR_CYAN, COLOR_BLACK);
    }

    TimeModule timeModule;
    SystemInfoModule sysModule;

    while (true) {
        timeModule.update();
        clear();
        int xMax, yMax;
        getmaxyx(stdscr, yMax, xMax);
        std::string time = timeModule.getRawData();
        int timeXPos = (xMax - time.length()) / 2;
        attron(COLOR_PAIR(1));
        mvprintw(1, timeXPos, "%s", time.c_str());
        attroff(COLOR_PAIR(1));
        attron(COLOR_PAIR(2));
        std::string sysInfo = sysModule.getRawData();
        std::istringstream iss(sysInfo);
        std::string line;
        int y = 3;
        while (std::getline(iss, line)) {
            mvprintw(y++, 2, "%s", line.c_str());
        }
        attroff(COLOR_PAIR(2));

        refresh();
        napms(1000);
    }

    endwin();
    return 0;
}
