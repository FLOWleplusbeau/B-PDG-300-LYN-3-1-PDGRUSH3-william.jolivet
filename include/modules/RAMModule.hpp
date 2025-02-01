/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** RAMModule
*/

#ifndef RAMMODULE_HPP_
    #define RAMMODULE_HPP_

#include "AModule.hpp"
#include <cstddef>

namespace Krell {
    class RAMModule : public AModule {
        public:
            RAMModule();
            ~RAMModule() override;

            void update() override;
            std::vector<std::string> getRawData() const override;
            
            size_t getTotal() const;
            size_t getFree() const;
            size_t getAvailable() const;
            size_t getBuffers() const;

        private:
            size_t _total;
            size_t _free;
            size_t _available;
            size_t _buffers;
            size_t _cached;
            std::vector<float> _ramUsageHistory;
    };
}
#endif /* !RAMMODULE_HPP_ */
