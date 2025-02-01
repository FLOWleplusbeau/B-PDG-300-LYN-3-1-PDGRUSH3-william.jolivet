/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** CpuUtils
*/

#ifndef CPUUTILS_HPP_
    #define CPUUTILS_HPP_

    #include <string>
    #include <vector>

class CpuUtils {
    public:
        struct CpuStats {
            double totalUsage;
            std::vector<double> perCoreUsage;
        };

        static CpuStats getCpuUsage();

        static int getNumCores();

    private:
        #if defined(__linux__)
        static CpuStats getLinuxCpuUsage();
        static std::vector<long> getLinuxStatsCPU(const std::string& statFile);
        #elif defined(__APPLE__)
        static CpuStats getMacCpuUsage();
        #endif
};

#endif /* !CPUUTILS_HPP_ */
