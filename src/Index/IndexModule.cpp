
#include "IndexModule.h"
#include <iostream>

using namespace std;

void IndexModule::insert(Parcel* parcel) {
    if (parcel == NULL) {
        return;
    }

    bst.insert(parcel);
    avl.insert(parcel);
}

Parcel* IndexModule::searchBST(int trackingId) const {
    return bst.search(trackingId);
}

Parcel* IndexModule::searchAVL(int trackingId) const {
    return avl.search(trackingId);
}

void IndexModule::displayBST() const {
    cout << "--------- BST ---------" << endl;
    bst.display();
}

void IndexModule::displayAVL() const {
    cout << "--------- AVL ---------" << endl;
    avl.display();
}

int IndexModule::bstHeight() const {
    return bst.height();
}

int IndexModule::avlHeight() const {
    return avl.height();
}

void IndexModule::compareTrees() const {
    cout << "--------- TREE COMPARISON ---------" << endl;
    cout << "BST Height: " << bst.height() << endl;
    cout << "AVL Height: " << avl.height() << endl;

    if (bst.height() > avl.height()) {
        cout << "AVL tree has a smaller height." << endl;
    }
    else if (bst.height() < avl.height()) {
        cout << "BST has a smaller height." << endl;
    }
    else {
        cout << "Both trees have equal height." << endl;
    }
}
