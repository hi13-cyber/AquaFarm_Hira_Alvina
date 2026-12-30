#include "FarmList.h"
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

FarmNode::FarmNode(Farm f) : data(f), next(nullptr) {}

FarmList::FarmList() : tail(nullptr), total(0) {}

FarmList::~FarmList() {
    if (tail == nullptr) return;
    FarmNode* p = tail->next;
    tail->next = nullptr;
    while (p != nullptr) {
        FarmNode* nextNode = p->next;
        delete p;
        p = nextNode;
    }
}

void FarmList::recalculate() {
    if (tail == nullptr) return;
    FarmNode* head = tail->next;
    FarmNode* p = head;
    int minute = DAY_START_MINUTE;
    do {
        p->data.startMinute = minute;
        minute += p->data.acres * MINUTES_PER_ACRE;
        p->data.endMinute = minute;
        p = p->next;
    } while (p != head);
}

bool FarmList::isEmpty() {
    return tail == nullptr;
}

int FarmList::count() {
    return total;
}

bool FarmList::addFarm(Farm f) {
    if (findFarm(f.id) != nullptr) return false;
    FarmNode* node = new FarmNode(f);
    if (tail == nullptr) {
        node->next = node;
        tail = node;
    } else {
        node->next = tail->next;
        tail->next = node;
        tail = node;
    }
    total++;
    recalculate();
    return true;
}

Farm* FarmList::findFarm(int id) {
    if (tail == nullptr) return nullptr;
    FarmNode* head = tail->next;
    FarmNode* p = head;
    do {
        if (p->data.id == id) return &p->data;
        p = p->next;
    } while (p != head);
    return nullptr;
}

bool FarmList::removeFarm(int id) {
    if (tail == nullptr) return false;
    FarmNode* prev = tail;
    FarmNode* cur = tail->next;
    do {
        if (cur->data.id == id) {
            if (cur == prev) {
                tail = nullptr;
            } else {
                prev->next = cur->next;
                if (cur == tail) tail = prev;
            }
            delete cur;
            total--;
            recalculate();
            return true;
        }
        prev = cur;
        cur = cur->next;
    } while (prev != tail);
    return false;
}

void FarmList::showAll() {
    if (tail == nullptr) {
        cout << "No farms added yet. Please add a farm first (option 7)." << endl;
        return;
    }
    cout << left << setw(6) << "ID"
         << setw(14) << "Farm"
         << setw(13) << "Crop"
         << setw(8) << "Acres"
         << setw(10) << "Moisture"
         << setw(7) << "Bore"
         << setw(10) << "Priority"
         << "Urgency" << endl;
    FarmNode* head = tail->next;
    FarmNode* p = head;
    do {
        const Farm& f = p->data;
        int priority = calculatePriority(f);
        string moisture = to_string(f.soilMoisture) + "%";
        cout << left << setw(6) << f.id
             << setw(14) << f.name
             << setw(13) << getCrop(f.cropIndex).name
             << setw(8) << f.acres
             << setw(10) << moisture
             << setw(7) << f.ownBoreId
             << setw(10) << priority
             << urgencyText(priority) << endl;
        p = p->next;
    } while (p != head);
}

void FarmList::showWarabandi() {
    if (tail == nullptr) {
        cout << "No farms added yet. Please add a farm first (option 7)." << endl;
        return;
    }
    cout << "Warabandi: 1 acre = " << MINUTES_PER_ACRE << " minutes. Day starts at "
         << timeText(DAY_START_MINUTE) << "." << endl;
    cout << left << setw(6) << "ID"
         << setw(14) << "Farm"
         << setw(13) << "Crop"
         << setw(8) << "Acres"
         << setw(10) << "Minutes"
         << "Time Slot" << endl;
    FarmNode* head = tail->next;
    FarmNode* p = head;
    do {
        const Farm& f = p->data;
        cout << left << setw(6) << f.id
             << setw(14) << f.name
             << setw(13) << getCrop(f.cropIndex).name
             << setw(8) << f.acres
             << setw(10) << f.acres * MINUTES_PER_ACRE
             << slotText(f) << endl;
        p = p->next;
    } while (p != head);
    cout << "After the last farm, the turn goes back to the first farm: Farm "
         << head->data.id << " (" << head->data.name << ")." << endl;
}
