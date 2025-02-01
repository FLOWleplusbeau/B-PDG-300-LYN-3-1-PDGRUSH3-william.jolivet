/*
** EPITECH PROJECT, 2025
** rush-03 [Dev Container: C++ @ desktop-linux]
** File description:
** SystemInfoModule
*/

#ifndef SYSTEMINFOMODULE_HPP_
    #define SYSTEMINFOMODULE_HPP_
    #include "IMonitorModule.hpp"

class SystemInfoModule : public IMonitorModule {
    public:
        SystemInfoModule();
        ~SystemInfoModule();
        void update() override;
        std::string getRawData() const override;

    protected:
    private:
        std::string     _username;
        std::string     _hostname;
        std::string     _osname;
        std::string     _kernel;
        void readUserName();
        void readHostName();
        void readOsName();
        void readKernelName();
};

#endif /* !SYSTEMINFOMODULE_HPP_ */
