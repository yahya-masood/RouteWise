#include "DispatchModule.h"
#include <iostream>

using namespace std;

bool DispatchModule::addNormalRequest(Parcel* parcel) {
    if (parcel == nullptr) {
        return false;
    }

    if (normalQueue.contains(parcel) || urgentHeap.contains(parcel)) {
        return false;
    }

    if (parcel->status == InTransit || parcel->status == Delivered) {
        return false;
    }

    if (normalQueue.enqueue(parcel)) {
        parcel->status = Pending;
        return true;
    }

    return false;
}

bool DispatchModule::addUrgentRequest(Parcel* parcel) {
    if (parcel == nullptr) {
        return false;
    }

    if (normalQueue.contains(parcel) || urgentHeap.contains(parcel)) {
        return false;
    }

    if (parcel->status == InTransit || parcel->status == Delivered) {
        return false;
    }

    if (urgentHeap.insert(parcel)) {
        parcel->status = Pending;
        return true;
    }

    return false;
}

Parcel* DispatchModule::processNextDelivery() {
    Parcel* parcel = nullptr;
    bool wasUrgent = false;

    if (!urgentHeap.empty()) {
        parcel = urgentHeap.extractMax();
        wasUrgent = true;
    } else if (!normalQueue.empty()) {
        parcel = normalQueue.dequeue();
    }

    if (parcel == nullptr) {
        cout << "No delivery is available to process." << endl;
        return nullptr;
    }

    UndoRecord record;
    record.parcel = parcel;
    record.previousStatus = parcel->status;
    record.operationType = 1;
    record.wasUrgent = wasUrgent;

    undoStack.push(record);
    parcel->status = InTransit;

    cout << "Delivery processing started. Tracking ID: "
         << parcel->trackingId << endl;

    return parcel;
}

bool DispatchModule::markDelivered(Parcel* parcel) {
    if (parcel == nullptr || parcel->status != InTransit) {
        return false;
    }

    UndoRecord record;
    record.parcel = parcel;
    record.previousStatus = parcel->status;
    record.operationType = 2;
    record.wasUrgent = false;

    undoStack.push(record);

    if (!historyList.add(parcel)) {
        UndoRecord unusedRecord;
        undoStack.pop(unusedRecord);
        return false;
    }

    parcel->status = Delivered;

    cout << "Parcel marked as delivered. Tracking ID: "
         << parcel->trackingId << endl;

    return true;
}

bool DispatchModule::undoLastOperation() {
    UndoRecord record;

    if (!undoStack.pop(record)) {
        cout << "There is no operation to undo." << endl;
        return false;
    }

    if (record.parcel == nullptr) {
        return false;
    }

    if (record.operationType == 2) {
        historyList.removeByParcel(record.parcel);
        record.parcel->status = record.previousStatus;

        cout << "Delivery completion undone. Tracking ID: "
             << record.parcel->trackingId << endl;

        return true;
    }

    if (record.operationType == 1) {
        record.parcel->status = record.previousStatus;

        bool restored = false;

        if (record.wasUrgent) {
            restored = urgentHeap.insert(record.parcel);
        } else {
            restored = normalQueue.enqueueFront(record.parcel);
        }

        if (!restored) {
            record.parcel->status = InTransit;
            undoStack.push(record);
            return false;
        }

        cout << "Delivery processing undone. Tracking ID: "
             << record.parcel->trackingId << endl;

        return true;
    }

    return false;
}

void DispatchModule::displayPending() const {
    cout << endl;
    cout << "========== URGENT DELIVERIES ==========" << endl;
    urgentHeap.display();

    cout << endl;
    cout << "========== NORMAL DELIVERIES ==========" << endl;
    normalQueue.display();

    cout << "Total pending deliveries: " << pendingCount() << endl;
}

void DispatchModule::displayHistory() const {
    cout << endl;
    cout << "========== DELIVERY HISTORY ==========" << endl;
    historyList.display();
}

int DispatchModule::pendingCount() const {
    return normalQueue.size() + urgentHeap.size();
}
