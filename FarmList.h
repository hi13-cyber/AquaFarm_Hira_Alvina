#ifndef FARMLIST_H
#define FARMLIST_H

#include "Farm.h"

struct FarmNode {
    Farm data;
    FarmNode* next;
    FarmNode(Farm f);
};

class FarmList {
private:
    FarmNode* tail;
    int total;
    void recalculate();

public:
    FarmList();
    ~FarmList();
    bool isEmpty();
    int count();
    bool addFarm(Farm f);
    Farm* findFarm(int id);
    bool removeFarm(int id);
    void showAll();
    void showWarabandi();
};

#endif
