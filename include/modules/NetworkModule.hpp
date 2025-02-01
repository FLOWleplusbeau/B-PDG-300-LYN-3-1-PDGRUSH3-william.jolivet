/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** NetworkModule
*/

#ifndef NETWORKMODULE_HPP_
#define NETWORKMODULE_HPP_

#include "../AModule.hpp"
#include <ifaddrs.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sstream>
#include <fstream>
#include <limits>
#include <iostream>
#include <string>
#include <vector>
#include <map>

namespace Krell {
    class NetworkModule : public AModule {
        public:
            NetworkModule();
            ~NetworkModule() override;

            void update() override;
            std::vector<std::string> getRawData() const override;

        protected:
        private:
            std::string _ipAddress;
            std::map<std::string, std::map<std::string, std::string>> _networkStats;

            void updateNetworkInfo();
            void updateNetworkStats();
    };
}

#endif /* !NETWORKMODULE_HPP_ */
