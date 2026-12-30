#include "Farm.h"
#include <iostream>
#include <iomanip>
#include <sstream>
using namespace std;

static const CropInfo crops[CROP_COUNT] = {
    {"Wheat", 1400, 7},
    {"Cotton", 1500, 10},
    {"Vegetables", 800, 2},
    {"Orchard", 1000, 3}
};

const CropInfo& getCrop(int index) {
    if (index < 0 || index >= CROP_COUNT) return crops[0];
    return crops[index];
}

void showCrops() {
    cout << left << setw(5) << "No."
         << setw(14) << "Crop"
         << setw(12) << "Max TDS"
         << "Can wait (days)" << endl;
    for (int i = 0; i < CROP_COUNT; i++) {
        cout << left << setw(5) << i + 1
             << setw(14) << crops[i].name
             << setw(12) << crops[i].maxTds
             << crops[i].droughtDays << endl;
    }
}

int calculatePriority(const Farm& f) {
    const CropInfo& crop = getCrop(f.cropIndex);
    return (100 - f.soilMoisture) + 100 / crop.droughtDays;
}

string urgencyText(int priority) {
    if (priority >= 100) return "CRITICAL";
    if (priority >= 60) return "HIGH";
    return "NORMAL";
}

int waterNeeded(const Farm& f) {
    return f.acres * LITERS_PER_ACRE;
}

string timeText(int minuteOfDay) {
    int day = minuteOfDay / 1440;
    int inDay = minuteOfDay % 1440;
    int hour24 = inDay / 60;
    int mins = inDay % 60;
    int hour12 = hour24 % 12;
    if (hour12 == 0) hour12 = 12;
    ostringstream out;
    out << setfill('0') << setw(2) << hour12 << ":" << setw(2) << mins;
    if (hour24 < 12) {
        out << " AM";
    } else {
        out << " PM";
    }
    if (day > 0) {
        out << " (Day " << day + 1 << ")";
    }
    return out.str();
}

string slotText(const Farm& f) {
    return timeText(f.startMinute) + " - " + timeText(f.endMinute);
}
