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
#include "../include/modules/CPUModule.hpp"
#include "../include/modules/NetworkModule.hpp"
#include "../include/modules/SoundModule.hpp"
#include "../include/modules/TemperatureModule.hpp"
#include "../include/displays/NCursesDisplay.hpp"
#include "../include/displays/SFMLDisplay.hpp"
#include "../include/modules/BatteryModule.hpp"

#include <iostream>

int main(int ac, char **av)
{
    try {
        Krell::Core core;

        auto sysInfo = std::make_shared<Krell::SystemInfo>();
        core.addModule("sysinfo", sysInfo);

        auto cpuInfo = std::make_shared<Krell::CPUModule>();
        core.addModule("cpuinfo", cpuInfo);

        auto dateTimeModule = std::make_shared<Krell::DateTimeModule>();
        dateTimeModule->setTimeFormat(Krell::DateTimeModule::TimeFormat::H24);
        dateTimeModule->setDateFormat(Krell::DateTimeModule::DateFormat::FULL_TEXT);
        core.addModule("datetime", dateTimeModule);

        auto ramModule = std::make_shared<Krell::RAMModule>();
        core.addModule("ram", ramModule);

        auto battery = std::make_shared<Krell::BatteryModule>();
        core.addModule("battery", battery);

        // auto networkModule = std::make_shared<Krell::NetworkModule>();
        // core.addModule("network", networkModule);

        // auto soundModule = std::make_shared<Krell::SoundModule>();
        // core.addModule("sound", soundModule);

        // auto temperatureModule = std::make_shared<Krell::TemperatureModule>();
        // core.addModule("temperature", temperatureModule);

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
