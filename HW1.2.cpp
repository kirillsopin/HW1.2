#include "Time.h"
#include "Bus.h"
#include <iostream>
using namespace std;

int main() {
    Time t1;
    cout << "Current time: ";
    t1.showTime();

    Time t2(23, 59, 50);
    cout << "Custom time: ";
    t2.showTime();

    cout << "\nTicking 15 seconds...\n";
    for (int i = 0;i < 15;i++) { t2.tickTime(); t2.showTime(); }

    cout << "\nSwitch to 12-hour format:\n";
    t2.setFormat(false);
    t2.showTime();

    cout << "\nAdding 2 hours and 90 minutes:\n";
    t2 += 2L;
    t2 += 90;
    t2.showTime();

    cout << "\nSubtracting 100 seconds:\n";
    t2 -= 100.0f;
    t2.showTime();

    cout << "\nComparison test with current time: ";
    if (t2 > t1) cout << "t2 is later than t1\n";
    else cout << "t2 is earlier or equal to t1\n";

    cout << "\nValidation test:\n";
    Time invalid(99, 99, 99);
    cout << "Is invalid time valid? " << (invalid.valid() ? "Yes" : "No") << endl;

    Time start(6, 0, 0);
    Time end(11, 0, 0);
    int routeMinutes = 30;
    int rest = 10;

    Bus b(start, end, routeMinutes, rest);
    b.printSchedule();

    return 0;
}

