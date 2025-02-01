/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** Core
*/

#ifndef CORE_HPP_
    #define CORE_HPP_

    #include "IModule.hpp"
    #include "IDisplay.hpp"
    #include <memory>
    #include <vector>
    #include <map>
    #include <string>

namespace Krell {

    class Core {
    public:
        Core();
        ~Core();
        Core(const Core&) = delete;
        Core& operator=(const Core&) = delete;

        void init();
        void run();
        void stop();
        bool isRunning() const;

        void addModule(const std::string& name, std::shared_ptr<IModule> module);
        void removeModule(const std::string& name);
        void enableModule(const std::string& name);
        void disableModule(const std::string& name);
        bool hasModule(const std::string& name) const;
        std::shared_ptr<IModule> getModule(const std::string& name) const;
        std::vector<std::shared_ptr<IModule>> getActiveModules() const;

        void setDisplay(std::shared_ptr<IDisplay> display);
        void switchDisplay(std::shared_ptr<IDisplay> newDisplay);
        std::vector<std::string> getAvailableModules() const;
        std::vector<std::string> getEnabledModules() const;

    private:
        bool _running;
        std::shared_ptr<IDisplay> _currentDisplay;

        std::map<std::string, std::shared_ptr<IModule>> _modules;

        void updateModules();
        void cleanupModules();
        void validateModuleOrder();
    };
}

#endif /* !CORE_HPP_ */
