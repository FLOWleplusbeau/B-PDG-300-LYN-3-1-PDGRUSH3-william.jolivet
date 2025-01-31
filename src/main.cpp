/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** main
*/

#include "../include/TimeModule.hpp"
#include <ncurses.h>

int main() {
    initscr();
    cbreak();
    noecho();
    curs_set(0);

    TimeModule tm;

    while (true) {
        tm.update();

        clear();

        int yMax, xMax;
        getmaxyx(stdscr, yMax, xMax);

        std::string time = tm.getCurrentTime();
        int yPos = yMax / 2;
        int xPos = (xMax - time.length()) / 2;


        mvprintw(yPos, xPos, "%s", time.c_str());

        refresh();

        napms(1000);
    }
    endwin();
    return (0);
}
