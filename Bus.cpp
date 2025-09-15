#include "Bus.h"

Bus::Bus(Time s, Time e, int duration, int rest) : start(s), end(e), routeDuration(duration), restTime(rest) {}

void Bus::printSchedule() const {
    Time current = start;
    while (true) {
        Time arrive = current; arrive.addMinutes(routeDuration);
        Time back = arrive; back.addMinutes(routeDuration);
        if (back > end) break;
        cout << current << " " << arrive << endl;
        cout << arrive << " " << back << endl;
        current = back; current.addMinutes(restTime);
    }
}
