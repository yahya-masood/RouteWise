
#include "RecordsModule.h"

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
