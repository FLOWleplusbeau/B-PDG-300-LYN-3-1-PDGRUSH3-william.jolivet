/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** DisplayManager
*/

#ifndef DISPLAYMANAGER_HPP_
    #define DISPLAYMANAGER_HPP_

    #include "../IDisplay.hpp"
#include <functional>
    #include <memory>
    #include <string>
    #include <map>

namespace Krell {
    class DisplayManager {
        public:
            static DisplayManager& getInstance();

            std::shared_ptr<IDisplay> createDisplay(const std::string& type);
            void registerDisplayType(const std::string& type,
                std::function<std::shared_ptr<IDisplay>()> factory);

        private:
            DisplayManager() = default;
            std::map<std::string, std::function<std::shared_ptr<IDisplay>()>> _factories;
    };
}

#endif /* !DISPLAYMANAGER_HPP_ */
