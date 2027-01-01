#include "TimeManager.h"

time_t TimeManager::getUtcTimestamp() {
    return time(nullptr);
}

double TimeManager::getUtcHoursDecimal(time_t utc) {
    struct tm utcTm;
    gmtime_r(&utc, &utcTm);
    return utcTm.tm_hour + (utcTm.tm_min / 60.0) + (utcTm.tm_sec / 3600.0);
}

LocalTimeInfo TimeManager::getLocalTimeInfo() {
    LocalTimeInfo info{};
    time_t now = time(nullptr);
    if (now <= 1704067200) {
        info.valid = false;
        return info;
    }

    struct tm localTm;
    localtime_r(&now, &localTm);
    info.valid = true;
    info.year = localTm.tm_year + 1900;
    info.month = localTm.tm_mon + 1;
    info.day = localTm.tm_mday;
    info.hour = localTm.tm_hour;
    info.minute = localTm.tm_min;
    info.second = localTm.tm_sec;
    info.isDst = (localTm.tm_isdst > 0);
    return info;
}
