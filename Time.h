#pragma once
#include <iostream>
using namespace std;

class Time
{
    int hour;
    int minutes;
    int seconds;
    bool format; // true = 24-hour format, false = 12-hour format

public:
    // ---- Constructors ----
    Time(); // Current local time
    Time(int hour, int minutes, int seconds, bool format = true);
    Time(const Time& obj);

    Time& operator = (const Time& obj);
    ~Time();

    // ---- Setters & Getters ----
    void setHour(int hour);
    int getHour() const;

    void setMinutes(int minutes);
    int getMinutes() const;

    void setSeconds(int seconds);
    int getSeconds() const;

    void setFormat(bool format);
    bool getFormat() const;

    // ---- Methods ----
    bool valid() const;
    void tickTime();
    void untickTime();
    void showTime() const;

    // ---- Comparison operators ----
    bool operator == (const Time& obj) const&;
    bool operator != (const Time& obj) const&;
    bool operator >  (const Time& obj) const&;
    bool operator <  (const Time& obj) const&;
    bool operator >= (const Time& obj) const&;
    bool operator <= (const Time& obj) const&;

    // ---- Assignment operators ----
    Time& operator += (float s);
    Time& operator -= (float s);
    Time& operator += (int m);
    Time& operator -= (int m);
    Time& operator += (long h);
    Time& operator -= (long h);

    // ---- Arithmetic operators ----
    Time operator + (float s) const&;
    Time operator - (float s) const&;
    Time operator + (int m) const&;
    Time operator - (int m) const&;
    Time operator + (long h) const&;
    Time operator - (long h) const&;
};



