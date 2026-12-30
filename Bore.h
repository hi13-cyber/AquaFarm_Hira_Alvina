#ifndef BORE_H
#define BORE_H

#include <string>

const int MAX_BORES = 100;
const double DANGER_PERCENT = 20.0;

struct Bore {
    int id;
    int depth;
    int tds;
    int capacity;
    int available;
    bool active;
};

struct BlendResult {
    bool possible;
    double ownPercent;
    double freshPercent;
};

std::string checkWater(int tds);
double levelPercent(const Bore& b);
bool inDanger(const Bore& b);
std::string boreState(const Bore& b);
BlendResult calculateBlend(int ownTds, int freshTds, int limitTds);
std::string percentText(double percent);
void printBoreHeader();
void printBoreRow(const Bore& b);

#endif
