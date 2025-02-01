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
#include <string>
#include <vector>
#include <map>

namespace Krell {
    class NetworkModule : public AModule {
        public:
            NetworkModule();
            ~NetworkModule() override;

            void update() override;
            std::string getNetworkStat(const std::string& interface, const std::string& key) const;
            std::vector<std::string> getRawData() const override;

        protected:
        private:
            std::string _ipAddress;
            std::string _publicIpAddress;
            std::map<std::string, std::map<std::string, std::string>> _networkStats;

            void updateNetworkInfo();
            void updateNetworkStats();
    };
}

#endif /* !NETWORKMODULE_HPP_ */
