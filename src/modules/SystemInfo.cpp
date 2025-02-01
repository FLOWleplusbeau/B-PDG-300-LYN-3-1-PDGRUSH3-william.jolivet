/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** SystemInfo
*/

#include "../../include/modules/SystemInfo.hpp"
#include <unistd.h>
#include <limits.h>
#include <sys/utsname.h>
#include <pwd.h>

#ifndef HOST_NAME_MAX
    #ifdef _POSIX_HOST_NAME_MAX
        #define HOST_NAME_MAX _POSIX_HOST_NAME_MAX
    #else
        #define HOST_NAME_MAX 255
    #endif
#endif

namespace Krell {
    SystemInfo::SystemInfo() : AModule(true, "System Information"), _hostname("Unknown"), _username("Unknown"), _osName("Unknown"), _kernelVersion("Unknown")
    {
        update();
    }

    SystemInfo::~SystemInfo()
    {
    }

    void SystemInfo::update()
    {
        updateHostname();
        updateUsername();
        updateOSInfo();
    }

    std::vector<std::string> SystemInfo::getRawData() const
    {
        return {
            "Hostname: " + this->_hostname,
            "Username: " + this->_username,
            "OS: " + this->_osName,
            "Kernel: " + this->_kernelVersion
        };
    }

    void SystemInfo::updateHostname()
    {
        std::vector<char> hostname(HOST_NAME_MAX + 1);
        if (gethostname(hostname.data(), hostname.size()) == 0) {
            this->_hostname = hostname.data();
        } else {
            this->_hostname = "Unknown";
        }
    }

    void SystemInfo::updateUsername()
    {
        struct passwd *pw = getpwuid(getuid());
        if (pw && pw->pw_name) {
            this->_username = pw->pw_name;
        } else {
            this->_username = "Unknown";
        }
    }

    void SystemInfo::updateOSInfo()
    {
        struct utsname unameData;
        if (uname(&unameData) == 0) {
            this->_osName = unameData.sysname;
            this->_kernelVersion = unameData.release;

            #ifdef __APPLE__
                this->_osName = "macOS";
                // Pour plus de détails sur la version de macOS
                FILE* stream = popen("sw_vers -productVersion", "r");
                if (stream) {
                    char buffer[256];
                    if (fgets(buffer, sizeof(buffer), stream) != nullptr) {
                        this->_kernelVersion = buffer;
                        // Enlever le newline à la fin si présent
                        if (!this->_kernelVersion.empty() && this->_kernelVersion.back() == '\n') {
                            this->_kernelVersion.pop_back();
                        }
                    }
                    pclose(stream);
                }

                // Détection du type de processeur (Intel/ARM)
                #ifdef __arm64__
                    this->_osName += " (Apple Silicon)";
                #else
                    _osName += " (Intel)";
                #endif
            #endif
        } else {
            this->_osName = "Unknown";
            this->_kernelVersion = "Unknown";
        }
    }
}
