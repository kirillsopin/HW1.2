#pragma once
#include "Time.h"
#include <iostream>
using namespace std;

class Bus {
    Time start;
    Time end;
    int routeDuration;
    int restTime;

public:
    Bus(Time s, Time e, int duration, int rest);
    void printSchedule() const;
};
