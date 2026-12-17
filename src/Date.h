#pragma once
#include <string>

class Date {
public:
    Date(int day, int month, int year);

    static bool isLeap(int year);
    static int daysInMonth(int month, int year);

    bool isValid() const;       // существует ли такая дата в календаре
    bool isInPast() const;      // строго меньше сегодняшней
    std::string toString() const;  // "ДД.ММ.ГГГГ"

    int day() const { return day_; }
    int month() const { return month_; }
    int year() const { return year_; }

private:
    int day_, month_, year_;
};