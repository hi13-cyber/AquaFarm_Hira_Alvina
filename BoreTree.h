#ifndef BORETREE_H
#define BORETREE_H

#include "Bore.h"

struct BoreNode {
    Bore data;
    BoreNode* left;
    BoreNode* right;
    BoreNode(Bore b);
};

class BoreTree {
private:
    BoreNode* root;
    int total;
    BoreNode* insertNode(BoreNode* node, Bore b, bool& added);
    BoreNode* searchNode(BoreNode* node, int id);
    BoreNode* removeNode(BoreNode* node, int id, bool& removed);
    void inorder(BoreNode* node);
    void collect(BoreNode* node, Bore* out[], int& n, int maxCount, bool onlyActive);
    void freshest(BoreNode* node, int excludeId, int minLiters, Bore*& best);
    void destroy(BoreNode* node);

public:
    BoreTree();
    ~BoreTree();
    bool isEmpty();
    int count();
    bool addBore(int id, int depth, int tds, int capacity);
    Bore* findBore(int id);
    bool removeBore(int id);
    void showAll();
    int collectBores(Bore* out[], int maxCount, bool onlyActive);
    Bore* findFreshest(int excludeId, int minLiters);
};

#endif
