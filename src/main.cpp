/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** main
*/

#include "../include/Core.hpp"
#include "../include/displays/NCursesDisplay.hpp"
#include "../include/displays/SFMLDisplay.hpp"

#include <iostream>

int main(int ac, char **av)
{
    try {
        Krell::Core core;
        core.addDefaultModules();
        std::shared_ptr<Krell::IDisplay> display;

        if (ac == 2 && std::string(av[1]) == "--sfml") {
            display = std::make_shared<Krell::SFMLDisplay>();
        } else {
            display = std::make_shared<Krell::NCursesDisplay>();
        }

        core.setDisplay(display);
        core.init();
        core.run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
