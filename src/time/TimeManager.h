#pragma once

#include <Arduino.h>
#include <time.h>

struct LocalTimeInfo {
    bool valid;
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
    bool isDst;
};

class TimeManager {
public:
    static time_t getUtcTimestamp();
    static double getUtcHoursDecimal(time_t utc);
    static LocalTimeInfo getLocalTimeInfo();
};
