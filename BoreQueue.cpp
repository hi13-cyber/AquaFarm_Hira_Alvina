#include "BoreQueue.h"

QueueNode::QueueNode(int id) : boreId(id), next(nullptr) {}

BoreQueue::BoreQueue() : frontNode(nullptr), rearNode(nullptr), total(0) {}

BoreQueue::~BoreQueue() {
    clear();
}

bool BoreQueue::isEmpty() {
    return frontNode == nullptr;
}

int BoreQueue::count() {
    return total;
}

void BoreQueue::enqueue(int boreId) {
    QueueNode* node = new QueueNode(boreId);
    if (rearNode == nullptr) {
        frontNode = node;
        rearNode = node;
    } else {
        rearNode->next = node;
        rearNode = node;
    }
    total++;
}

bool BoreQueue::dequeue(int& boreId) {
    if (frontNode == nullptr) return false;
    QueueNode* node = frontNode;
    boreId = node->boreId;
    frontNode = frontNode->next;
    if (frontNode == nullptr) rearNode = nullptr;
    delete node;
    total--;
    return true;
}

int BoreQueue::toArray(int out[], int maxCount) {
    int n = 0;
    QueueNode* p = frontNode;
    while (p != nullptr && n < maxCount) {
        out[n] = p->boreId;
        n++;
        p = p->next;
    }
    return n;
}

bool BoreQueue::removeId(int boreId) {
    int n = total;
    bool found = false;
    for (int i = 0; i < n; i++) {
        int x = 0;
        dequeue(x);
        if (x == boreId) {
            found = true;
        } else {
            enqueue(x);
        }
    }
    return found;
}

bool BoreQueue::moveToBack(int boreId) {
    if (!removeId(boreId)) return false;
    enqueue(boreId);
    return true;
}

void BoreQueue::clear() {
    int x = 0;
    while (dequeue(x)) {
    }
}
