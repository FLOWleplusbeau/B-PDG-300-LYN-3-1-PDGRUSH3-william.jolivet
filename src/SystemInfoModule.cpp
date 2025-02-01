/*
** EPITECH PROJECT, 2025
** rush-03 [Dev Container: C++ @ desktop-linux]
** File description:
** SystemInfoModule
*/

#include "../include/SystemInfoModule.hpp"
#include <fstream>
#include <unistd.h>
#include <pwd.h>
#include <sys/utsname.h>
#include <sstream>

SystemInfoModule::SystemInfoModule()
{
    update();
}

SystemInfoModule::~SystemInfoModule() = default;

void SystemInfoModule::update()
{
    readUserName();
    readHostName();
    readOsName();
    readKernelName();
}

void SystemInfoModule::readUserName()
{
    struct passwd *pw = getpwuid(getuid());
    if (!pw->pw_name) {
        _username = "unknow";
        return;
    }
    _username = pw->pw_name;
}

void SystemInfoModule::readHostName()
{
    char host[256];

    if (gethostname(host, sizeof(host)) == 0) {
        _hostname = host;
    } else {
        _hostname = "unknown";
    }
}

void SystemInfoModule::readOsName()
{
    std::ifstream os_release("/etc/os-release");
    std::string line;
    
    while (std::getline(os_release, line)) {
        if (line.find("PRETTY_NAME=") != std::string::npos) {
            _osname = line.substr(line.find("=") + 1);
            // Enlever les guillemets
            _osname = _osname.substr(1, _osname.length() - 2);
            break;
        }
    }
}

void SystemInfoModule::readKernelName()
{
    struct utsname unameData;

    if (uname(&unameData) == 0) {
        _kernel = unameData.release;
    } else {
        _kernel = "unknown";
    }
}

std::string SystemInfoModule::getRawData() const
{
    std::ostringstream oss;

    oss << "System Information\n"
        << "Username: " << _username << "\n"
        << "Hostname: " << _hostname << "\n"
        << "OS: " << _osname << "\n"
        << "Kernel: " << _kernel;
    return oss.str();
}
