#ifndef DISPATCHMODULE_H
#define DISPATCHMODULE_H

#include "Queue.h"
#include "Heap.h"
#include "Stack.h"
#include "HistoryList.h"

class DispatchModule {
private:
    Queue normalQueue;
    Heap urgentHeap;
    Stack undoStack;
    HistoryList historyList;

public:
    bool addNormalRequest(Parcel* parcel);
    bool addUrgentRequest(Parcel* parcel);
    Parcel* processNextDelivery();
    bool markDelivered(Parcel* parcel);
    bool undoLastOperation();
    void displayPending() const;
    void displayHistory() const;
    int pendingCount() const;
};

#endif
