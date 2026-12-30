#include "FarmHeap.h"

FarmHeap::FarmHeap() : size(0), counter(0) {}

bool FarmHeap::higher(const Request& a, const Request& b) {
    if (a.priority != b.priority) return a.priority > b.priority;
    return a.order < b.order;
}

void FarmHeap::moveUp(int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (!higher(data[i], data[parent])) break;
        Request temp = data[i];
        data[i] = data[parent];
        data[parent] = temp;
        i = parent;
    }
}

void FarmHeap::moveDown(int i) {
    while (true) {
        int leftChild = 2 * i + 1;
        int rightChild = 2 * i + 2;
        int best = i;
        if (leftChild < size && higher(data[leftChild], data[best])) best = leftChild;
        if (rightChild < size && higher(data[rightChild], data[best])) best = rightChild;
        if (best == i) break;
        Request temp = data[i];
        data[i] = data[best];
        data[best] = temp;
        i = best;
    }
}

bool FarmHeap::isEmpty() {
    return size == 0;
}

int FarmHeap::count() {
    return size;
}

bool FarmHeap::insertRequest(const Request& r) {
    if (size >= MAX_REQUESTS) return false;
    data[size] = r;
    moveUp(size);
    size++;
    return true;
}

bool FarmHeap::insert(int farmId, int priority) {
    Request r;
    r.farmId = farmId;
    r.priority = priority;
    r.order = counter;
    counter++;
    return insertRequest(r);
}

bool FarmHeap::extractMax(Request& out) {
    if (size == 0) return false;
    out = data[0];
    data[0] = data[size - 1];
    size--;
    if (size > 0) moveDown(0);
    return true;
}

bool FarmHeap::contains(int farmId) {
    for (int i = 0; i < size; i++) {
        if (data[i].farmId == farmId) return true;
    }
    return false;
}

bool FarmHeap::removeFarm(int farmId) {
    Request keep[MAX_REQUESTS];
    int n = 0;
    for (int i = 0; i < size; i++) {
        if (data[i].farmId != farmId) {
            keep[n] = data[i];
            n++;
        }
    }
    bool found = (n != size);
    size = 0;
    for (int i = 0; i < n; i++) {
        insertRequest(keep[i]);
    }
    return found;
}

int FarmHeap::toSortedArray(Request out[]) {
    FarmHeap copy = *this;
    int n = 0;
    Request r;
    while (copy.extractMax(r)) {
        out[n] = r;
        n++;
    }
    return n;
}
