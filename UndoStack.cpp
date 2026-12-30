#include "UndoStack.h"
#include <iostream>
#include <iomanip>
using namespace std;

StackNode::StackNode(Transaction t) : data(t), next(nullptr) {}

UndoStack::UndoStack() : topNode(nullptr), total(0) {}

UndoStack::~UndoStack() {
    Transaction t;
    while (pop(t)) {
    }
}

bool UndoStack::isEmpty() {
    return topNode == nullptr;
}

int UndoStack::count() {
    return total;
}

void UndoStack::push(Transaction t) {
    StackNode* node = new StackNode(t);
    node->next = topNode;
    topNode = node;
    total++;
}

bool UndoStack::pop(Transaction& t) {
    if (topNode == nullptr) return false;
    StackNode* node = topNode;
    t = node->data;
    topNode = topNode->next;
    delete node;
    total--;
    return true;
}

void UndoStack::showHistory() {
    if (topNode == nullptr) {
        cout << "No allocation history yet." << endl;
        return;
    }
    cout << left << setw(6) << "No."
         << setw(7) << "Farm"
         << setw(20) << "Bore(s)"
         << setw(18) << "Liters"
         << "Warabandi Slot" << endl;
    StackNode* p = topNode;
    while (p != nullptr) {
        const Transaction& t = p->data;
        string bores = "Bore " + to_string(t.boreId1);
        string liters = to_string(t.liters1);
        if (t.boreId2 != 0) {
            bores += " + Bore " + to_string(t.boreId2);
            liters += " + " + to_string(t.liters2);
        }
        cout << left << setw(6) << t.number
             << setw(7) << t.farmId
             << setw(20) << bores
             << setw(18) << liters
             << t.slot << endl;
        p = p->next;
    }
    cout << "(Top row is the latest. Undo removes the top row.)" << endl;
}
