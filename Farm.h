#ifndef FARM_H
#define FARM_H

#include <string>

const int MAX_FARMS = 100;
const int CROP_COUNT = 4;
const int LITERS_PER_ACRE = 500;
const int MINUTES_PER_ACRE = 20;
const int DAY_START_MINUTE = 480;
const int WATERED_MOISTURE = 90;

struct CropInfo {
    std::string name;
    int maxTds;
    int droughtDays;
};

struct Farm {
    int id;
    std::string name;
    int cropIndex;
    int acres;
    int soilMoisture;
    int ownBoreId;
    int startMinute;
    int endMinute;
};

const CropInfo& getCrop(int index);
void showCrops();
int calculatePriority(const Farm& f);
std::string urgencyText(int priority);
int waterNeeded(const Farm& f);
std::string timeText(int minuteOfDay);
std::string slotText(const Farm& f);

#endif
