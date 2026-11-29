#ifndef INDEXMODULE_H
#define INDEXMODULE_H

#include <iostream>
#include "../Models.h"
#include "BST.h"
#include "AVL.h"

using namespace std;

class IndexModule {
private:
    BST bst;
    AVL avl;

public:
    void insert(Parcel* parcel);

    Parcel* searchBST(int trackingId) const;
    Parcel* searchAVL(int trackingId) const;

    void displayBST() const;
    void displayAVL() const;

    int bstHeight() const;
    int avlHeight() const;

    void compareTrees() const;
};

#endif