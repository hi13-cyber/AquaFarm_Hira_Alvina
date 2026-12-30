#ifndef BOREQUEUE_H
#define BOREQUEUE_H

struct QueueNode {
    int boreId;
    QueueNode* next;
    QueueNode(int id);
};

class BoreQueue {
private:
    QueueNode* frontNode;
    QueueNode* rearNode;
    int total;

public:
    BoreQueue();
    ~BoreQueue();
    bool isEmpty();
    int count();
    void enqueue(int boreId);
    bool dequeue(int& boreId);
    int toArray(int out[], int maxCount);
    bool removeId(int boreId);
    bool moveToBack(int boreId);
    void clear();
};

#endif
