#ifndef FARMHEAP_H
#define FARMHEAP_H

const int MAX_REQUESTS = 100;

struct Request {
    int farmId;
    int priority;
    int order;
};

class FarmHeap {
private:
    Request data[MAX_REQUESTS];
    int size;
    int counter;
    bool higher(const Request& a, const Request& b);
    void moveUp(int i);
    void moveDown(int i);

public:
    FarmHeap();
    bool isEmpty();
    int count();
    bool insert(int farmId, int priority);
    bool insertRequest(const Request& r);
    bool extractMax(Request& out);
    bool contains(int farmId);
    bool removeFarm(int farmId);
    int toSortedArray(Request out[]);
};

#endif
