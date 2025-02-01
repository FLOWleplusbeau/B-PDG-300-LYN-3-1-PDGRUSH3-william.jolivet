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
    NetworkModule::NetworkModule()
        : AModule(true, "Network"), _publicIpAddress("")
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
        data.push_back("Public IP Address: " + this->_publicIpAddress);
        data.push_back("Private IP Address: " + this->_ipAddress);
        data.push_back("");

        for (const auto& [interface, _] : this->_networkStats) {
            data.push_back("Interface: " + interface);
            data.push_back("Recus: " + getNetworkStat(interface, "RBytes") + "B (" + getNetworkStat(interface, "RPackets") + " packets)");
            data.push_back(getNetworkStat(interface, "RDrops") + " drops, " + getNetworkStat(interface, "RErrors") + " error(s)");
            data.push_back("Transmis: " + getNetworkStat(interface, "TBytes") + "B (" + getNetworkStat(interface, "TPackets") + " packets)");
            data.push_back(getNetworkStat(interface, "TDrops") + " drops, " + getNetworkStat(interface, "TErrors") + " error(s)");
            data.push_back("");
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
                if (this->_publicIpAddress == "")
                    this->_publicIpAddress = addr;
                std::string ipAddress = addr;

                if (ipAddress.substr(0, 3) == "10." ||
                    ipAddress.substr(0, 8) == "192.168." ||
                    (ipAddress.substr(0, 7) == "172." && std::stoi(ipAddress.substr(7, 2)) >= 16 && std::stoi(ipAddress.substr(7, 2)) <= 31)) {
                    this->_ipAddress = ipAddress;
                    break;
                }
            }
        }
        freeifaddrs(ifa);
    }

    std::string NetworkModule::getNetworkStat(const std::string& interface, const std::string& key) const
    {
        if (this->_networkStats.find(interface) != this->_networkStats.end() &&
            this->_networkStats.at(interface).find(key) != this->_networkStats.at(interface).end()) {
            return (this->_networkStats.at(interface).at(key));
        }
        return "";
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
            interface = interface.substr(0, interface.size() - 1);

            // assign values to the variables
            iss >> rxBytes >> rxPackets >> rxErrors >> rxDrops;
            std::string tmp;
            for(size_t i = 0; i < 4; ++i) iss >> tmp;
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
