/*
** EPITECH PROJECT, 2025
** rush-03
** File description:
** DateTimeModule
*/

#ifndef DATETIMEMODULE_HPP_
    #define DATETIMEMODULE_HPP_

    #include "IModule.hpp"
    #include <string>
    #include <vector>
    #include <chrono>
    #include <map>

namespace Krell {
    class DateTimeModule : public IModule {
        public:
            enum class TimeFormat {
                H24,    // 24-hour format
                H12     // 12-hour format
            };

            enum class DateFormat {
                ISO,            // YYYY-MM-DD
                EUROPEAN,       // DD/MM/YYYY
                AMERICAN,       // MM/DD/YYYY
                FULL_TEXT       // Monday, January 1st 2024
            };

            DateTimeModule();
            ~DateTimeModule() override = default;

            void update() override;
            std::string getName() const override;
            std::vector<std::string> getData() const override;
            bool isEnabled() const override;
            void setEnabled(bool state) override;

            void setTimeFormat(TimeFormat format);
            void setDateFormat(DateFormat format);
            void setShowSeconds(bool show);
            void setShowTimezone(bool show);
            void setTimeZone(const std::string& timezone);

        private:
            bool _enabled;
            TimeFormat _timeFormat;
            DateFormat _dateFormat;
            bool _showSeconds;
            bool _showTimezone;
            std::string _timezone;
            
            std::string _currentTime;
            std::string _currentDate;
            std::string _currentTimezone;
            std::string _uptime;

            std::string formatTime(const std::chrono::system_clock::time_point& time) const;
            std::string formatDate(const std::chrono::system_clock::time_point& time) const;
            std::string getUptime() const;
            std::string getWeekDay(int wday) const;
            std::string getMonth(int month) const;
            std::string getOrdinalSuffix(int day) const;
    };
}

#endif /* !DATETIMEMODULE_HPP_ */
