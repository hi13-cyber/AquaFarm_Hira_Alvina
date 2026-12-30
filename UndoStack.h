#ifndef UNDOSTACK_H
#define UNDOSTACK_H

#include <string>

struct Transaction {
    int number;
    int farmId;
    int boreId1;
    int liters1;
    int boreId2;
    int liters2;
    int prevMoisture;
    std::string slot;
};

struct StackNode {
    Transaction data;
    StackNode* next;
    StackNode(Transaction t);
};

class UndoStack {
private:
    StackNode* topNode;
    int total;

public:
    UndoStack();
    ~UndoStack();
    bool isEmpty();
    int count();
    void push(Transaction t);
    bool pop(Transaction& t);
    void showHistory();
};

#endif
