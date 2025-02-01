/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** DisplayManager
*/

#include "../../include/displays/DisplayManager.hpp"
#include <stdexcept>

namespace Krell {
    DisplayManager& DisplayManager::getInstance()
    {
        static DisplayManager instance;
        return instance;
    }

    std::shared_ptr<IDisplay> DisplayManager::createDisplay(const std::string& type)
    {
        auto it = this->_factories.find(type);
        if (it == this->_factories.end())
            throw std::runtime_error("Unknown display type: " + type);
        return it->second();
    }

    void DisplayManager::registerDisplayType(const std::string& type,
        std::function<std::shared_ptr<IDisplay>()> factory)
        {
        this->_factories[type] = factory;
    }
}
