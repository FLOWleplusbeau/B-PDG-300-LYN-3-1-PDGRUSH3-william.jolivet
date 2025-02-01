/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** IModule
*/

#ifndef IMODULE_HPP_
    #define IMODULE_HPP_

    #include <string>
    #include <vector>
    #include "displays/IGraphics.hpp"
    #include <memory>

namespace Krell {
    class IModule {
        public:
            virtual ~IModule() = default;

            virtual void update() = 0;
            virtual std::string getName() const = 0;
            virtual std::vector<std::string> getRawData() const = 0;
            virtual std::vector<std::shared_ptr<IGraphics>> getGraphics() = 0;
            virtual bool isEnabled() const = 0;
            virtual void setEnabled(bool state) = 0;
    };
}

#endif /* !IMODULE_HPP_ */
