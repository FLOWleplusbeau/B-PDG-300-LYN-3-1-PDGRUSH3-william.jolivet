/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** DateTimeModule
*/

#include "modules/DateTimeModule.hpp"
#include <ctime>
#include <iomanip>
#include <sstream>
#include <chrono>

#ifdef __APPLE__
    #include <sys/sysctl.h>
#else
    #include <sys/sysinfo.h>
#endif

namespace Krell {
    DateTimeModule::DateTimeModule() :
        _enabled(true),
        _timeFormat(TimeFormat::H24),
        _dateFormat(DateFormat::ISO),
        _showSeconds(true),
        _showTimezone(true),
        _timezone("Local")
    {
        update();
    }

    void DateTimeModule::update()
    {
        auto now = std::chrono::system_clock::now();
        this->_currentTime = formatTime(now);
        this->_currentDate = formatDate(now);
        this->_uptime = getUptime();

        if (this->_showTimezone) {
            std::time_t time = std::chrono::system_clock::to_time_t(now);
            std::tm local_tm = *std::localtime(&time);
            char timezone[6];
            std::strftime(timezone, sizeof(timezone), "%z", &local_tm);
            this->_currentTimezone = timezone;
        }
    }

    std::string DateTimeModule::getName() const
    {
        return "Date & Time";
    }

    std::vector<std::string> DateTimeModule::getData() const
    {
        std::vector<std::string> data;
        data.push_back("Time: " + this->_currentTime);
        data.push_back("Date: " + this->_currentDate);
        if (this->_showTimezone) {
            data.push_back("Timezone: " + this->_currentTimezone);
        }
        data.push_back("Uptime: " + this->_uptime);
        return data;
    }

    bool DateTimeModule::isEnabled() const
    {
        return this->_enabled;
    }

    void DateTimeModule::setEnabled(bool state)
    {
        this->_enabled = state;
    }

    void DateTimeModule::setTimeFormat(TimeFormat format)
    {
        this->_timeFormat = format;
    }

    void DateTimeModule::setDateFormat(DateFormat format)
    {
        this->_dateFormat = format;
    }

    void DateTimeModule::setShowSeconds(bool show)
    {
        this->_showSeconds = show;
    }

    void DateTimeModule::setShowTimezone(bool show)
    {
        this->_showTimezone = show;
    }

    void DateTimeModule::setTimeZone(const std::string& timezone)
    {
        this->_timezone = timezone;
    }

    std::string DateTimeModule::formatTime(const std::chrono::system_clock::time_point& time) const
    {
        std::time_t t = std::chrono::system_clock::to_time_t(time);
        std::tm local_tm = *std::localtime(&t);
        std::stringstream ss;

        if (this->_timeFormat == TimeFormat::H24) {
            ss << std::setfill('0') << std::setw(2) << local_tm.tm_hour;
        } else {
            int hour12 = (local_tm.tm_hour % 12) == 0 ? 12 : local_tm.tm_hour % 12;
            ss << std::setfill('0') << std::setw(2) << hour12;
        }

        ss << ":" << std::setfill('0') << std::setw(2) << local_tm.tm_min;
        
        if (this->_showSeconds) {
            ss << ":" << std::setfill('0') << std::setw(2) << local_tm.tm_sec;
        }

        if (this->_timeFormat == TimeFormat::H12) {
            ss << (local_tm.tm_hour >= 12 ? " PM" : " AM");
        }

        return ss.str();
    }

    std::string DateTimeModule::formatDate(const std::chrono::system_clock::time_point& time) const
    {
        std::time_t t = std::chrono::system_clock::to_time_t(time);
        std::tm local_tm = *std::localtime(&t);
        std::stringstream ss;

        switch (this->_dateFormat) {
            case DateFormat::ISO:
                ss << (local_tm.tm_year + 1900) << "-"
                << std::setfill('0') << std::setw(2) << (local_tm.tm_mon + 1) << "-"
                << std::setfill('0') << std::setw(2) << local_tm.tm_mday;
                break;

            case DateFormat::EUROPEAN:
                ss << std::setfill('0') << std::setw(2) << local_tm.tm_mday << "/"
                << std::setfill('0') << std::setw(2) << (local_tm.tm_mon + 1) << "/"
                << (local_tm.tm_year + 1900);
                break;

            case DateFormat::AMERICAN:
                ss << std::setfill('0') << std::setw(2) << (local_tm.tm_mon + 1) << "/"
                << std::setfill('0') << std::setw(2) << local_tm.tm_mday << "/"
                << (local_tm.tm_year + 1900);
                break;

            case DateFormat::FULL_TEXT:
                ss << getWeekDay(local_tm.tm_wday) << ", "
                << getMonth(local_tm.tm_mon) << " "
                << local_tm.tm_mday << getOrdinalSuffix(local_tm.tm_mday) << " "
                << (local_tm.tm_year + 1900);
                break;
        }

        return ss.str();
    }

    std::string DateTimeModule::getUptime() const
    {
        #ifdef __APPLE__
            struct timeval boottime;
            size_t len = sizeof(boottime);
            int mib[2] = { CTL_KERN, KERN_BOOTTIME };
            
            if (sysctl(mib, 2, &boottime, &len, NULL, 0) < 0) {
                return "Unknown";
            }
            
            time_t uptime = time(NULL) - boottime.tv_sec;
        #else
            struct sysinfo si;
            if (sysinfo(&si) < 0) {
                return "Unknown";
            }
            time_t uptime = si.uptime;
        #endif

        int days = uptime / (24 * 3600);
        int hours = (uptime % (24 * 3600)) / 3600;
        int minutes = (uptime % 3600) / 60;
        int seconds = uptime % 60;

        std::stringstream ss;
        if (days > 0) ss << days << "d ";
        if (hours > 0) ss << hours << "h ";
        ss << minutes << "m ";
        ss << seconds << "s";

        return ss.str();
    }

    std::string DateTimeModule::getWeekDay(int wday) const
    {
        static const std::string weekdays[] = {
            "Sunday", "Monday", "Tuesday", "Wednesday",
            "Thursday", "Friday", "Saturday"
        };
        return weekdays[wday];
    }

    std::string DateTimeModule::getMonth(int month) const
    {
        static const std::string months[] = {
            "January", "February", "March", "April", "May", "June",
            "July", "August", "September", "October", "November", "December"
        };
        return months[month];
    }

    std::string DateTimeModule::getOrdinalSuffix(int day) const
    {
        if (day >= 11 && day <= 13) return "th";
        
        switch (day % 10) {
            case 1: return "st";
            case 2: return "nd";
            case 3: return "rd";
            default: return "th";
        }
    }
}
