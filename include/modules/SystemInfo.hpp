/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** SystemInfo
*/

#ifndef SYSTEMINFO_HPP_
    #define SYSTEMINFO_HPP_

    #include "IModule.hpp"
    #include <string>
    #include <vector>
    #include <cstdio>

namespace Krell {
    class SystemInfo : public IModule {
        public:
            SystemInfo();
            ~SystemInfo() override = default;

            void update() override;
            std::string getName() const override;
            std::vector<std::string> getData() const override;
            bool isEnabled() const override;
            void setEnabled(bool state) override;

            // Getters additionnels
            const std::string& getHostname() const { return _hostname; }
            const std::string& getUsername() const { return _username; }
            const std::string& getOSName() const { return _osName; }
            const std::string& getKernelVersion() const { return _kernelVersion; }

            // Méthodes utilitaires
            static bool isAppleSilicon() {
                #if defined(__APPLE__) && defined(__arm64__)
                    return true;
                #else
                    return false;
                #endif
            }

        private:
            bool _enabled;
            std::string _hostname;
            std::string _username;
            std::string _osName;
            std::string _kernelVersion;

            void updateHostname();
            void updateUsername();
            void updateOSInfo();

        protected:
            // Méthodes protégées pour les classes dérivées potentielles
            virtual void onUpdate() {}
    };
}

#endif /* !SYSTEMINFO_HPP_ */
