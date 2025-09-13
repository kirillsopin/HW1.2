#include "Time.h"
#include <ctime>


Time::Time() {
    time_t now = time(0);
    tm local{};
#ifdef _WIN32
    localtime_s(&local, &now);
#else
    local = *localtime(&now);
#endif
    hour = local.tm_hour;
    minutes = local.tm_min;
    seconds = local.tm_sec;
    format = true;
}

Time::Time(int hour, int minutes, int seconds, bool format) {
    this->hour = hour;
    this->minutes = minutes;
    this->seconds = seconds;
    this->format = format;
}

Time::Time(const Time& obj) {
    hour = obj.hour;
    minutes = obj.minutes;
    seconds = obj.seconds;
    format = obj.format;
}

Time& Time::operator = (const Time& obj) {
    if (this != &obj) {
        hour = obj.hour;
        minutes = obj.minutes;
        seconds = obj.seconds;
        format = obj.format;
    }
    return *this;
}

Time::~Time() {}


void Time::setHour(int hour) { this->hour = hour; }
int Time::getHour() const { return hour; }

void Time::setMinutes(int minutes) { this->minutes = minutes; }
int Time::getMinutes() const { return minutes; }

void Time::setSeconds(int seconds) { this->seconds = seconds; }
int Time::getSeconds() const { return seconds; }

void Time::setFormat(bool format) { this->format = format; }
bool Time::getFormat() const { return format; }


bool Time::valid() const {
    return (hour >= 0 && hour < 24) &&
        (minutes >= 0 && minutes < 60) &&
        (seconds >= 0 && seconds < 60);
}

void Time::tickTime() {
    seconds++;
    if (seconds >= 60) { seconds = 0; minutes++; }
    if (minutes >= 60) { minutes = 0; hour++; }
    if (hour >= 24) hour = 0;
}

void Time::untickTime() {
    seconds--;
    if (seconds < 0) { seconds = 59; minutes--; }
    if (minutes < 0) { minutes = 59; hour--; }
    if (hour < 0) hour = 23;
}

void Time::showTime() const {
    int h = hour;
    string suffix = "";
    if (!format) {
        suffix = (h >= 12) ? " PM" : " AM";
        h = h % 12;
        if (h == 0) h = 12;
    }
    cout << (h < 10 ? "0" : "") << h << ":"
        << (minutes < 10 ? "0" : "") << minutes << ":"
        << (seconds < 10 ? "0" : "") << seconds
        << suffix << endl;
}


bool Time::operator == (const Time& obj) const& {
    return hour == obj.hour && minutes == obj.minutes && seconds == obj.seconds;
}

bool Time::operator != (const Time& obj) const& { return !(*this == obj); }

bool Time::operator > (const Time& obj) const& {
    if (hour != obj.hour) return hour > obj.hour;
    if (minutes != obj.minutes) return minutes > obj.minutes;
    return seconds > obj.seconds;
}

bool Time::operator < (const Time& obj) const& { return obj > *this; }
bool Time::operator >= (const Time& obj) const& { return !(*this < obj); }
bool Time::operator <= (const Time& obj) const& { return !(*this > obj); }


Time& Time::operator += (float s) {
    int addSec = static_cast<int>(s);
    seconds += addSec;
    while (seconds >= 60) { seconds -= 60; minutes++; }
    while (minutes >= 60) { minutes -= 60; hour++; }
    hour %= 24;
    return *this;
}

Time& Time::operator -= (float s) {
    int subSec = static_cast<int>(s);
    seconds -= subSec;
    while (seconds < 0) { seconds += 60; minutes--; }
    while (minutes < 0) { minutes += 60; hour--; }
    if (hour < 0) hour += 24;
    return *this;
}

Time& Time::operator += (int m) {
    minutes += m;
    while (minutes >= 60) { minutes -= 60; hour++; }
    hour %= 24;
    return *this;
}

Time& Time::operator -= (int m) {
    minutes -= m;
    while (minutes < 0) { minutes += 60; hour--; }
    if (hour < 0) hour += 24;
    return *this;
}

Time& Time::operator += (long h) {
    hour += h;
    hour %= 24;
    return *this;
}

Time& Time::operator -= (long h) {
    hour -= h;
    while (hour < 0) hour += 24;
    return *this;
}


Time Time::operator + (float s) const& { Time t(*this); t += s; return t; }
Time Time::operator - (float s) const& { Time t(*this); t -= s; return t; }
Time Time::operator + (int m) const& { Time t(*this); t += m; return t; }
Time Time::operator - (int m) const& { Time t(*this); t -= m; return t; }
Time Time::operator + (long h) const& { Time t(*this); t += h; return t; }
Time Time::operator - (long h) const& { Time t(*this); t -= h; return t; }
