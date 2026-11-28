
#include "RecordsModule.h"
#include <iostream>

using namespace std;

RecordsModule::RecordsModule(int initialCapacity) : parcelTable(initialCapacity) {

    if (initialCapacity <= 0) {
        initialCapacity = 10;
    }

    parcelCapacity = initialCapacity;
    parcelCountValue = 0;

    parcels = new Parcel*[parcelCapacity];

    for (int i = 0; i < parcelCapacity; i++) {
        parcels[i] = NULL;
    }
}

RecordsModule::~RecordsModule() {

    for (int i = 0; i < parcelCountValue; i++) {
        delete parcels[i];
    }

    delete[] parcels;

    parcels = NULL;
    parcelCountValue = 0;
    parcelCapacity = 0;
}

bool RecordsModule::resizeParcelArray() {

    int newCapacity = parcelCapacity * 2;

    Parcel** newArray = new Parcel*[newCapacity];

    for (int i = 0; i < parcelCountValue; i++) {
        newArray[i] = parcels[i];
    }

    delete[] parcels;

    parcels = newArray;
    parcelCapacity = newCapacity;

    return true;
}

bool RecordsModule::addCustomer(const Customer& customer) {

    if (findCustomer(customer.customerId) != NULL) {
        return false;
    }

    return customers.add(customer);
}

Customer* RecordsModule::findCustomer(int customerId) {

    return customers.find(customerId);
}

int RecordsModule::customerCount() const {

    return customers.getCount();
}

Parcel* RecordsModule::addParcel(const Parcel& parcel) {

    if (findParcel(parcel.trackingId) != NULL) {
        return NULL;
    }

    if (parcelCountValue == parcelCapacity) {
        resizeParcelArray();
    }

    Parcel* newParcel = new Parcel;

    *newParcel = parcel;

    if (parcelTable.insert(newParcel) == false) {
        delete newParcel;
        return NULL;
    }

    parcels[parcelCountValue] = newParcel;

    parcelCountValue++;

    return newParcel;
}


Parcel* RecordsModule::findParcel(int trackingId) {

    return parcelTable.search(trackingId);
}

int RecordsModule::parcelCount() const {

    return parcelCountValue;
}

void RecordsModule::displayCustomers() const {

    customers.display();
}

void RecordsModule::displayParcels() const {

    if (parcelCountValue == 0) {
        cout << "No parcels found." << endl;
        return;
    }

    for (int i = 0; i < parcelCountValue; i++) {

        cout << "Tracking ID: " << parcels[i]->trackingId << endl;
        cout << "Customer ID: " << parcels[i]->customerId << endl;
        cout << "Source: " << parcels[i]->source << endl;
        cout << "Destination: " << parcels[i]->destination << endl;
        cout << "Weight: " << parcels[i]->weight << endl;
        cout << "Priority: " << parcels[i]->priority << endl;

        cout << "Status: ";

        if (parcels[i]->status == Registered) {
            cout << "Registered" << endl;
        }
        else if (parcels[i]->status == Pending) {
            cout << "Pending" << endl;
        }
        else if (parcels[i]->status == InTransit) {
            cout << "In Transit" << endl;
        }
        else if (parcels[i]->status == Delivered) {
            cout << "Delivered" << endl;
        }

        cout << "------------------------" << endl;
    }
}
