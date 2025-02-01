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
    #include <functional>
    #include <mutex>
    #include <queue>

namespace Krell {
    enum class DisplayType {
        TEXT,
        GRAPHICAL
    };

    struct Event {
        enum class Type {
            QUIT,
            TOGGLE_MODULE,
            SWITCH_DISPLAY,
            RELOAD_CONFIG,
            ADD_MODULE,
            REMOVE_MODULE,
            REORDER_MODULE
        };
        Type type;
        std::string data;
        std::shared_ptr<void> payload;
    };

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
        void reorderModule(const std::string& name, size_t newPosition);
        std::shared_ptr<IModule> getModule(const std::string& name) const;
        std::vector<std::shared_ptr<IModule>> getActiveModules() const;

        // Display management
        void setDisplay(std::shared_ptr<IDisplay> display);
        void switchDisplay(std::shared_ptr<IDisplay> newDisplay);
        void setDisplayType(DisplayType type);
        DisplayType getCurrentDisplayType() const { return _currentDisplayType; }

        // Event system
        void pushEvent(const Event& event);
        void processEvents();
        void registerEventCallback(Event::Type type, std::function<void(const Event&)> callback);

        // Configuration
        void loadConfig(const std::string& configFile);
        void saveConfig(const std::string& configFile) const;
        void setRefreshRate(int milliseconds);

    private:
        // Core state
        bool _running;
        std::mutex _mutex;
        int _refreshRate;
        DisplayType _currentDisplayType;

        // Display
        std::shared_ptr<IDisplay> _currentDisplay;
        
        // Modules
        std::map<std::string, std::shared_ptr<IModule>> _modules;
        std::vector<std::string> _moduleOrder;

        // Event system
        std::queue<Event> _eventQueue;
        std::map<Event::Type, std::vector<std::function<void(const Event&)>>> _eventCallbacks;

        // Internal methods
        void updateModules();
        void handleDisplaySwitch(DisplayType newType);
        void cleanupModules();
        void validateModuleOrder();
        
        // Configuration helpers
        struct Config {
            struct ModuleConfig {
                bool enabled;
                size_t order;
                std::map<std::string, std::string> settings;
            };
            
            DisplayType defaultDisplay;
            int refreshRate;
            std::map<std::string, ModuleConfig> modules;
        };
        
        Config _config;
        void applyConfig(const Config& config);
        void loadDefaultConfig();

        // Error handling
        class CoreException : public std::runtime_error {
        public:
            explicit CoreException(const std::string& message) 
                : std::runtime_error(message) {}
        };

    protected:
        // Protected methods for derived implementations
        virtual void onInit() {}
        virtual void onCleanup() {}
        virtual void onModuleAdd(const std::string&) {}
        virtual void onModuleRemove(const std::string&) {}
        virtual void onDisplaySwitch() {}

    public:
        // Static methods for system compatibility
        static bool isSystemCompatible();
        static std::string getSystemInfo();
        
        // Factory methods for module creation
        template<typename T, typename... Args>
        std::shared_ptr<IModule> createModule(Args&&... args) {
            return std::make_shared<T>(std::forward<Args>(args)...);
        }

        // Utility methods
        std::vector<std::string> getAvailableModules() const;
        std::vector<std::string> getEnabledModules() const;
        void dumpState(std::ostream& os) const;  // For debugging

        // Module template helpers
        template<typename T>
        std::shared_ptr<T> getModuleAs(const std::string& name) {
            auto module = getModule(name);
            return std::dynamic_pointer_cast<T>(module);
        }

        // Performance monitoring
        struct Performance {
            double avgUpdateTime;
            double avgRenderTime;
            int fps;
        };
        Performance getPerformanceStats() const;
    };
}

#endif /* !CORE_HPP_ */
