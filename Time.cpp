#include "Time.h"
#include <ctime>
#include <iostream>
using namespace std;

void Time::normalize() {
    int total = hour * 3600 + minutes * 60 + seconds;
    if (total < 0) total = 0;
    total %= 24 * 3600;
    hour = total / 3600;
    minutes = (total % 3600) / 60;
    seconds = total % 60;
}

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

Time::Time(int h, int m, int s, bool f) {
    hour = h; minutes = m; seconds = s; format = f;
    normalize();
}

Time::Time(const Time& obj) {
    hour = obj.hour;
    minutes = obj.minutes;
    seconds = obj.seconds;
    format = obj.format;
}

Time& Time::operator=(const Time& obj) {
    if (this != &obj) {
        hour = obj.hour;
        minutes = obj.minutes;
        seconds = obj.seconds;
        format = obj.format;
    }
    return *this;
}

Time::~Time() {}

void Time::setHour(int h) { hour = h; normalize(); }
int Time::getHour() const { return hour; }
void Time::setMinutes(int m) { minutes = m; normalize(); }
int Time::getMinutes() const { return minutes; }
void Time::setSeconds(int s) { seconds = s; normalize(); }
int Time::getSeconds() const { return seconds; }
void Time::setFormat(bool f) { format = f; }
bool Time::getFormat() const { return format; }

bool Time::valid() const { return hour >= 0 && hour < 24 && minutes >= 0 && minutes < 60 && seconds >= 0 && seconds < 60; }
void Time::tickTime() { seconds++; normalize(); }
void Time::untickTime() { seconds--; normalize(); }
void Time::showTime() const {
    int h = hour;
    string suffix = "";
    if (!format) {
        suffix = (h >= 12) ? " PM" : " AM";
        h = h % 12;
        if (h == 0) h = 12;
    }
    cout << (h < 10 ? "0" : "") << h << ":" << (minutes < 10 ? "0" : "") << minutes << ":" << (seconds < 10 ? "0" : "") << seconds << suffix << endl;
}

bool Time::operator==(const Time& obj) const { return hour == obj.hour && minutes == obj.minutes && seconds == obj.seconds; }
bool Time::operator!=(const Time& obj) const { return !(*this == obj); }
bool Time::operator>(const Time& obj) const { if (hour != obj.hour) return hour > obj.hour; if (minutes != obj.minutes) return minutes > obj.minutes; return seconds > obj.seconds; }
bool Time::operator<(const Time& obj) const { return obj > *this; }
bool Time::operator>=(const Time& obj) const { return !(*this < obj); }
bool Time::operator<=(const Time& obj) const { return !(*this > obj); }

Time& Time::operator+=(float s) { seconds += static_cast<int>(s); normalize(); return *this; }
Time& Time::operator-=(float s) { seconds -= static_cast<int>(s); normalize(); return *this; }
Time& Time::operator+=(int m) { minutes += m; normalize(); return *this; }
Time& Time::operator-=(int m) { minutes -= m; normalize(); return *this; }
Time& Time::operator+=(long h) { hour += h; normalize(); return *this; }
Time& Time::operator-=(long h) { hour -= h; normalize(); return *this; }

Time Time::operator+(float s) const { Time t(*this); t += s; return t; }
Time Time::operator-(float s) const { Time t(*this); t -= s; return t; }
Time Time::operator+(int m) const { Time t(*this); t += m; return t; }
Time Time::operator-(int m) const { Time t(*this); t -= m; return t; }
Time Time::operator+(long h) const { Time t(*this); t += h; return t; }
Time Time::operator-(long h) const { Time t(*this); t -= h; return t; }

Time& Time::operator++() { seconds++; normalize(); return *this; }
Time Time::operator++(int) { Time tmp(*this); ++(*this); return tmp; }
Time& Time::operator--() { seconds--; normalize(); return *this; }
Time Time::operator--(int) { Time tmp(*this); --(*this); return tmp; }

void Time::addMinutes(int m) { minutes += m; normalize(); }

ostream& operator<<(ostream& os, const Time& t) {
    int h = t.hour;
    string suffix = "";
    if (!t.format) { suffix = (h >= 12) ? " PM" : " AM"; h = h % 12; if (h == 0) h = 12; }
    os << (h < 10 ? "0" : "") << h << ":" << (t.minutes < 10 ? "0" : "") << t.minutes << ":" << (t.seconds < 10 ? "0" : "") << t.seconds << suffix;
    return os;
}

istream& operator>>(istream& is, Time& t) {
    char colon;
    is >> t.hour >> colon >> t.minutes >> colon >> t.seconds;
    t.normalize();
    return is;
}
