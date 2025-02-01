/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** main
*/

#include "../include/Core.hpp"
#include "../include/modules/SystemInfo.hpp"
#include "../include/modules/DateTimeModule.hpp"
#include "../include/modules/RAMModule.hpp"
#include "../include/displays/DisplayManager.hpp"
#include "../include/displays/NCursesDisplay.hpp"
#include <iostream>
#include <stdexcept>

// int main(void)
// {
//     try {
//         Krell::Core core;

//         auto sysInfo = std::make_shared<Krell::SystemInfo>();
//         core.addModule("sysinfo", sysInfo);

//         auto dateTimeModule = std::make_shared<Krell::DateTimeModule>();
//         dateTimeModule->setTimeFormat(Krell::DateTimeModule::TimeFormat::H24);
//         dateTimeModule->setDateFormat(Krell::DateTimeModule::DateFormat::FULL_TEXT);
//         core.addModule("datetime", dateTimeModule);

//         auto ramModule = std::make_shared<Krell::RAMModule>();
//         core.addModule("ram", ramModule);

//         auto display = std::make_shared<Krell::NCursesDisplay>();
//         core.setDisplay(display);

//         core.init();
//         core.run();
//     } catch (const std::exception& e) {
//         std::cerr << "Error: " << e.what() << std::endl;
//         return 1;
//     }
//     return 0;
// }
//

int main(void) {
    Krell::RAMModule ram;
    ram.update();
    std::cout << ram.getName() << std::endl;
    auto l = ram.getRawData();
    for (auto i : l) {
        std::cout << i << std::endl;
    }
    return 0;
}
