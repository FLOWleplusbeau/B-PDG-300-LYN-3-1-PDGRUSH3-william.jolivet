/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** NetworkModule
*/

#include "../../include/modules/NetworkModule.hpp"
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>

namespace Krell {
    NetworkModule::NetworkModule() : AModule(true, "Network")
    {
        update();
    }

    NetworkModule::~NetworkModule()
    {
    }

    void NetworkModule::update()
    {
        updateNetworkInfo();
        updateNetworkStats();
    }

    std::vector<std::string> NetworkModule::getRawData() const
    {
        std::vector<std::string> data;
        data.push_back("IP Address: " + this->_ipAddress);

        for (const auto& [interface, stats] : this->_networkStats) {
            data.push_back("Interface: " + interface);
            for (const auto& [key, value] : stats) {
                data.push_back(key + ": " + value);
            }
        }

        return data;
    }

    void NetworkModule::updateNetworkInfo()
    {
        struct ifaddrs *ifa;
        struct ifaddrs *ifa_curr;
        struct sockaddr_in *ifa_addr;
        char addr[INET_ADDRSTRLEN];

        getifaddrs(&ifa);
        for (ifa_curr = ifa; ifa_curr != nullptr; ifa_curr = ifa_curr->ifa_next) {
            if (ifa_curr->ifa_addr != nullptr && ifa_curr->ifa_addr->sa_family == AF_INET) {
                ifa_addr = (struct sockaddr_in *) ifa_curr->ifa_addr;
                inet_ntop(AF_INET, &ifa_addr->sin_addr, addr, sizeof(addr));
                this->_ipAddress = addr;
                break;
            }
        }
        freeifaddrs(ifa);
    }

    void NetworkModule::updateNetworkStats()
    {
        std::ifstream netDevFile("/proc/net/dev");
        std::string line;

        if (!netDevFile.is_open()) {
            std::cerr << "Failed to open /proc/net/dev" << std::endl;
            return;
        }

        // Skip the first two lines
        std::getline(netDevFile, line);
        std::getline(netDevFile, line);

        while (std::getline(netDevFile, line)) {
            std::istringstream iss(line);
            std::string interface;
            std::map<std::string, std::string> stats;
            unsigned long rxBytes, rxPackets, rxErrors, rxDrops;
            unsigned long txBytes, txPackets, txErrors, txDrops;

            iss >> interface;
            interface = interface.substr(0, interface.size() - 1); // Remove trailing ':'

            iss >> rxBytes >> rxPackets >> rxErrors >> rxDrops;
            // Skip remainings columns of rx
            iss.ignore(std::numeric_limits<std::streamsize>::max(), ' ');
            iss.ignore(std::numeric_limits<std::streamsize>::max(), ' ');
            iss.ignore(std::numeric_limits<std::streamsize>::max(), ' ');
            iss.ignore(std::numeric_limits<std::streamsize>::max(), ' ');
            iss >> txBytes >> txPackets >> txErrors >> txDrops;

            stats["RBytes"] = std::to_string(rxBytes);
            stats["RPackets"] = std::to_string(rxPackets);
            stats["RErrors"] = std::to_string(rxErrors);
            stats["RDrops"] = std::to_string(rxDrops);
            stats["TBytes"] = std::to_string(txBytes);
            stats["TPackets"] = std::to_string(txPackets);
            stats["TErrors"] = std::to_string(txErrors);
            stats["TDrops"] = std::to_string(txDrops);

            this->_networkStats[interface] = stats;
        }

        netDevFile.close();
    }
}
