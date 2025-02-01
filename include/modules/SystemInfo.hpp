/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** SystemInfo
*/

#ifndef SYSTEMINFO_HPP_
    #define SYSTEMINFO_HPP_

    #include "../AModule.hpp"
    #include <string>
    #include <cstdio>

namespace Krell {
    class SystemInfo : public AModule {
        public:
            SystemInfo();
            ~SystemInfo() override;

            void update() override;
            std::vector<std::string> getRawData() const override;

            const std::string &getHostname() const;
            const std::string &getUsername() const;
            const std::string &getOSName() const;
            const std::string &getKernelVersion() const;

        private:
            std::string _hostname;
            std::string _username;
            std::string _osName;
            std::string _kernelVersion;

            void updateHostname();
            void updateUsername();
            void updateOSInfo();
    };
}

#endif /* !SYSTEMINFO_HPP_ */
