/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** Core
*/

#include "../include/Core.hpp"
#include <chrono>
#include <thread>
#include <stdexcept>

namespace Krell {
    Core::Core() : _running(false), _currentDisplay(nullptr) {}

    Core::~Core()
    {
        stop();
    }

    void Core::init()
    {
        if (!this->_currentDisplay)
            throw std::runtime_error("No display set");
        this->_currentDisplay->init();
    }

    void Core::run()
    {
        this->_running = true;
        const int REFRESH_RATE = 100;

        while (this->_running) {
            auto start = std::chrono::steady_clock::now();

            this->updateModules();
            this->_currentDisplay->handleEvents();
            this->_currentDisplay->draw(this->getActiveModules());
            this->_currentDisplay->refresh();

            auto end = std::chrono::steady_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::milliseconds>
                (end - start).count();

            if (duration < REFRESH_RATE) {
                std::this_thread::sleep_for(
                    std::chrono::milliseconds(REFRESH_RATE - duration)
                );
            }
        }
    }

    void Core::stop()
    {
        this->_running = false;
        if (this->_currentDisplay)
            this->_currentDisplay->cleanup();
    }


    bool Core::isRunning() const
    {
        return this->_running;
    }

    void Core::addModule(const std::string& name, std::shared_ptr<IModule> module)
    {
        if (this->_modules.find(name) != this->_modules.end())
            throw std::runtime_error("Module already exists: " + name);
        this->_modules[name] = module;
    }

    void Core::removeModule(const std::string& name)
    {
        if (this->_modules.find(name) == this->_modules.end())
            throw std::runtime_error("Module not found: " + name);
        this->_modules.erase(name);
    }

    void Core::enableModule(const std::string& name)
    {
        auto it = this->_modules.find(name);
        if (it == this->_modules.end())
            throw std::runtime_error("Module not found: " + name);
        it->second->setEnabled(true);
    }

    void Core::disableModule(const std::string& name)
    {
        auto it = this->_modules.find(name);
        if (it == this->_modules.end())
            throw std::runtime_error("Module not found: " + name);
        it->second->setEnabled(false);
    }

    void Core::setDisplay(std::shared_ptr<IDisplay> display)
    {
        this->_currentDisplay = display;
    }

    void Core::switchDisplay(std::shared_ptr<IDisplay> newDisplay)
    {
        if (this->_currentDisplay)
            this->_currentDisplay->cleanup();
        this->_currentDisplay = newDisplay;
        this->_currentDisplay->init();
    }

    void Core::updateModules()
    {
        for (auto& [name, module] : this->_modules) {
            if (module->isEnabled())
                module->update();
        }
    }

    std::vector<std::shared_ptr<IModule>> Core::getActiveModules() const
    {
        std::vector<std::shared_ptr<IModule>> activeModules;
        for (const auto& [name, module] : this->_modules) {
            if (module->isEnabled())
                activeModules.push_back(module);
        }
        return activeModules;
    }
}
