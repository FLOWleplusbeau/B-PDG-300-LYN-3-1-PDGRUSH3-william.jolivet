/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** CPUUtils
*/

#include "../../include/utils/CpuUtils.hpp"
#include <thread>
#include <fstream>
#include <sstream>
#include <iostream>
#include <chrono>

#if defined(__APPLE__)
#include <mach/mach_init.h>
#include <mach/mach_host.h>
#include <mach/host_info.h>
#include <sys/sysctl.h>
#include <mach/mach.h>
#endif

CpuUtils::CpuStats CpuUtils::getCpuUsage() {
    #if defined(__linux__)
    return getLinuxCpuUsage();
    #elif defined(__APPLE__)
    return getMacCpuUsage();
    #else
    throw std::runtime_error("Unsupported operating system");
    #endif
}

int CpuUtils::getNumCores() {
    return std::thread::hardware_concurrency();
}

#if defined(__linux__)
std::vector<long> CpuUtils::getLinuxStatsCPU(const std::string& statFile) {
    std::ifstream fileStat(statFile);
    std::string line;
    std::vector<long> values;

    if (std::getline(fileStat, line)) {
        std::istringstream ss(line);
        std::string cpu;
        ss >> cpu;

        long value;
        while (ss >> value) {
            values.push_back(value);
        }
    }

    return values;
}

CpuUtils::CpuStats CpuUtils::getLinuxCpuUsage() {
    CpuStats stats;
    const int numCores = getNumCores();

    auto stat1 = getLinuxStatsCPU("/proc/stat");

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    auto stat2 = getLinuxStatsCPU("/proc/stat");

    if (stat1.size() >= 4 && stat2.size() >= 4) {
        long total_time1 = stat1[0] + stat1[1] + stat1[2] + stat1[3];
        long total_time2 = stat2[0] + stat2[1] + stat2[2] + stat2[3];

        long idle_time1 = stat1[3];
        long idle_time2 = stat2[3];

        long total_delta = total_time2 - total_time1;
        long idle_delta = idle_time2 - idle_time1;

        stats.totalUsage = 100.0 * (1.0 - static_cast<double>(idle_delta) / total_delta);
    }

    std::ifstream fileStat("/proc/stat");
    std::string line;
    stats.perCoreUsage.resize(numCores);

    std::getline(fileStat, line);

    for (int i = 0; i < numCores && std::getline(fileStat, line); ++i) {
        if (line.find("cpu") != 0) continue;

        std::istringstream ss(line);
        std::string cpu;
        long user, nice, system, idle, iowait, irq, softirq;

        ss >> cpu >> user >> nice >> system >> idle >> iowait >> irq >> softirq;

        long total = user + nice + system + idle + iowait + irq + softirq;
        stats.perCoreUsage[i] = 100.0 * (1.0 - static_cast<double>(idle) / total);
    }

    return stats;
}

#elif defined(__APPLE__)
CpuUtils::CpuStats CpuUtils::getMacCpuUsage() {
    CpuStats stats;
    const int numCores = getNumCores();
    natural_t numCPUs = 0;
    processor_cpu_load_info_t cpuLoad;
    mach_msg_type_number_t numCPUInfo;

    kern_return_t err = host_processor_info(mach_host_self(),
                                          PROCESSOR_CPU_LOAD_INFO,
                                          &numCPUs,
                                          (processor_info_array_t*)&cpuLoad,
                                          &numCPUInfo);

    if (err == KERN_SUCCESS) {
        stats.perCoreUsage.resize(numCores);
        double totalUsage = 0;

        for (natural_t i = 0; i < numCPUs; i++) {
            long total = cpuLoad[i].cpu_ticks[CPU_STATE_USER] +
                        cpuLoad[i].cpu_ticks[CPU_STATE_SYSTEM] +
                        cpuLoad[i].cpu_ticks[CPU_STATE_IDLE] +
                        cpuLoad[i].cpu_ticks[CPU_STATE_NICE];

            long idle = cpuLoad[i].cpu_ticks[CPU_STATE_IDLE];

            double usage = 100.0 * (1.0 - static_cast<double>(idle) / total);
            stats.perCoreUsage[i] = usage;
            totalUsage += usage;
        }

        stats.totalUsage = totalUsage / numCPUs;
        vm_deallocate(mach_task_self(), (vm_address_t)cpuLoad, numCPUInfo);
    }

    return stats;
}
#endif
