/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** AModule
*/

#ifndef AMODULE_HPP_
    #define AMODULE_HPP_

    #include <string>
    #include <vector>

#include "IModule.hpp"

namespace Krell {
    class AModule: virtual public IModule {
        public:
            AModule();
            AModule(std::string name);
            AModule(bool enable, std::string name);
            virtual ~AModule();

            virtual void update();
            virtual std::string getName() const;
            virtual std::vector<std::string> getRawData() const;
            virtual std::vector<Chart> getCharts();
            virtual bool isEnabled() const;
            virtual void setEnabled(bool state);

            static bool isAppleSilicon() {
                #if defined(__APPLE__) && defined(__arm64__)
                    return true;
                #else
                    return false;
                #endif
            }
        protected:
            bool _enabled;
            std::string _name;
    };
}

#endif /* !AMODULE_HPP_ */
