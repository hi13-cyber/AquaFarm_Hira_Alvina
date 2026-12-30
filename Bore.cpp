#include "Bore.h"
#include <iostream>
#include <iomanip>
#include <sstream>
using namespace std;

string checkWater(int tds) {
    if (tds < 500) return "Drinkable";
    if (tds <= 1500) return "Irrigation Only";
    return "Not Usable";
}

double levelPercent(const Bore& b) {
    if (b.capacity <= 0) return 0.0;
    return b.available * 100.0 / b.capacity;
}

bool inDanger(const Bore& b) {
    return levelPercent(b) < DANGER_PERCENT;
}

string boreState(const Bore& b) {
    if (b.active) return "Active";
    return "Inactive / Recharging";
}

BlendResult calculateBlend(int ownTds, int freshTds, int limitTds) {
    BlendResult r;
    r.possible = false;
    r.ownPercent = 0.0;
    r.freshPercent = 0.0;
    if (ownTds <= limitTds) {
        r.possible = true;
        r.ownPercent = 100.0;
        return r;
    }
    if (freshTds >= limitTds) return r;
    double x = (double)(limitTds - freshTds) / (double)(ownTds - freshTds);
    r.possible = true;
    r.ownPercent = x * 100.0;
    r.freshPercent = 100.0 - r.ownPercent;
    return r;
}

string percentText(double percent) {
    ostringstream out;
    out << fixed << setprecision(1) << percent << "%";
    return out.str();
}

void printBoreHeader() {
    cout << left << setw(6) << "ID"
         << setw(11) << "Depth(ft)"
         << setw(8) << "TDS"
         << setw(17) << "Quality"
         << setw(18) << "Water(L)"
         << setw(8) << "Level"
         << "State" << endl;
}

void printBoreRow(const Bore& b) {
    string water = to_string(b.available) + "/" + to_string(b.capacity);
    string level = to_string((int)levelPercent(b)) + "%";
    cout << left << setw(6) << b.id
         << setw(11) << b.depth
         << setw(8) << b.tds
         << setw(17) << checkWater(b.tds)
         << setw(18) << water
         << setw(8) << level
         << boreState(b) << endl;
}
