#include "Date.h"
#include <ctime>
#include <cstdio>

Date::Date(int day, int month, int year)
    : day_(day), month_(month), year_(year) {}

bool Date::isLeap(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int Date::daysInMonth(int month, int year) {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeap(year)) return 29;
    return days[month - 1];
}

bool Date::isValid() const {
    if (year_ < 1 || month_ < 1 || month_ > 12) return false;
    return day_ >= 1 && day_ <= daysInMonth(month_, year_);
}

bool Date::isInPast() const {
    std::time_t t = std::time(nullptr);
    std::tm* now = std::localtime(&t);
    int ny = now->tm_year + 1900, nm = now->tm_mon + 1, nd = now->tm_mday;
    if (year_ != ny) return year_ < ny;
    if (month_ != nm) return month_ < nm;
    return day_ < nd;
}

std::string Date::toString() const {
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%02d.%02d.%04d", day_, month_, year_);
    return buf;
}