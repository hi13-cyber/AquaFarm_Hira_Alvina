#include "BoreTree.h"
#include <iostream>
using namespace std;

BoreNode::BoreNode(Bore b) : data(b), left(nullptr), right(nullptr) {}

BoreTree::BoreTree() : root(nullptr), total(0) {}

BoreTree::~BoreTree() {
    destroy(root);
}

BoreNode* BoreTree::insertNode(BoreNode* node, Bore b, bool& added) {
    if (node == nullptr) {
        added = true;
        return new BoreNode(b);
    }
    if (b.id < node->data.id) {
        node->left = insertNode(node->left, b, added);
    } else if (b.id > node->data.id) {
        node->right = insertNode(node->right, b, added);
    }
    return node;
}

BoreNode* BoreTree::searchNode(BoreNode* node, int id) {
    if (node == nullptr || node->data.id == id) return node;
    if (id < node->data.id) return searchNode(node->left, id);
    return searchNode(node->right, id);
}

BoreNode* BoreTree::removeNode(BoreNode* node, int id, bool& removed) {
    if (node == nullptr) return nullptr;
    if (id < node->data.id) {
        node->left = removeNode(node->left, id, removed);
    } else if (id > node->data.id) {
        node->right = removeNode(node->right, id, removed);
    } else {
        removed = true;
        if (node->left == nullptr) {
            BoreNode* rightChild = node->right;
            delete node;
            return rightChild;
        }
        if (node->right == nullptr) {
            BoreNode* leftChild = node->left;
            delete node;
            return leftChild;
        }
        BoreNode* successor = node->right;
        while (successor->left != nullptr) {
            successor = successor->left;
        }
        node->data = successor->data;
        bool ignore = false;
        node->right = removeNode(node->right, successor->data.id, ignore);
    }
    return node;
}

void BoreTree::inorder(BoreNode* node) {
    if (node == nullptr) return;
    inorder(node->left);
    printBoreRow(node->data);
    inorder(node->right);
}

void BoreTree::collect(BoreNode* node, Bore* out[], int& n, int maxCount, bool onlyActive) {
    if (node == nullptr) return;
    collect(node->left, out, n, maxCount, onlyActive);
    if (n < maxCount && (!onlyActive || node->data.active)) {
        out[n] = &node->data;
        n++;
    }
    collect(node->right, out, n, maxCount, onlyActive);
}

void BoreTree::freshest(BoreNode* node, int excludeId, int minLiters, Bore*& best) {
    if (node == nullptr) return;
    freshest(node->left, excludeId, minLiters, best);
    Bore& b = node->data;
    if (b.active && b.id != excludeId && b.available >= minLiters) {
        if (best == nullptr || b.tds < best->tds) {
            best = &b;
        }
    }
    freshest(node->right, excludeId, minLiters, best);
}

void BoreTree::destroy(BoreNode* node) {
    if (node == nullptr) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

bool BoreTree::isEmpty() {
    return root == nullptr;
}

int BoreTree::count() {
    return total;
}

bool BoreTree::addBore(int id, int depth, int tds, int capacity) {
    Bore b;
    b.id = id;
    b.depth = depth;
    b.tds = tds;
    b.capacity = capacity;
    b.available = capacity;
    b.active = true;
    bool added = false;
    root = insertNode(root, b, added);
    if (added) total++;
    return added;
}

Bore* BoreTree::findBore(int id) {
    BoreNode* node = searchNode(root, id);
    if (node == nullptr) return nullptr;
    return &node->data;
}

bool BoreTree::removeBore(int id) {
    bool removed = false;
    root = removeNode(root, id, removed);
    if (removed) total--;
    return removed;
}

void BoreTree::showAll() {
    if (root == nullptr) {
        cout << "No bores added yet. Please add a bore first (option 1)." << endl;
        return;
    }
    printBoreHeader();
    inorder(root);
}

int BoreTree::collectBores(Bore* out[], int maxCount, bool onlyActive) {
    int n = 0;
    collect(root, out, n, maxCount, onlyActive);
    return n;
}

Bore* BoreTree::findFreshest(int excludeId, int minLiters) {
    Bore* best = nullptr;
    freshest(root, excludeId, minLiters, best);
    return best;
}
