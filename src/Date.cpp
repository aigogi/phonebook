
#include "Date.h"

#include <cstdio>
#include <ctime>

Date::Date(int day, int month, int year)
    : day_(day), month_(month), year_(year) {}

bool Date::isLeap(int year) {
    return (year % 4 == 0 && year % 100 != 0)
        || (year % 400 == 0);
}

int Date::daysInMonth(int month, int year) {
    static const int days[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (month < 1 || month > 12) {
        return 0;
    }

    if (month == 2 && isLeap(year)) {
        return 29;
    }

    return days[month - 1];
}

bool Date::isValid() const {
    if (year_ < 1 || month_ < 1 || month_ > 12) {
        return false;
    }

    return day_ >= 1 && day_ <= daysInMonth(month_, year_);
}

bool Date::isInPast() const {
    std::time_t currentTime = std::time(nullptr);
    std::tm* now = std::localtime(&currentTime);

    if (now == nullptr) {
        return false;
    }

    int currentYear = now->tm_year + 1900;
    int currentMonth = now->tm_mon + 1;
    int currentDay = now->tm_mday;

    if (year_ != currentYear) {
        return year_ < currentYear;
    }

    if (month_ != currentMonth) {
        return month_ < currentMonth;
    }

    return day_ < currentDay;
}

std::string Date::toString() const {
    char buffer[16];

    std::snprintf(
        buffer,
        sizeof(buffer),
        "%02d.%02d.%04d",
        day_,
        month_,
        year_
    );

    return buffer;
}
