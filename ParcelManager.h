#ifndef PARCEL_MANAGER_H
#define PARCEL_MANAGER_H

#include "Parcel.h"
using namespace std;

// Owns all parcel records. Only this class deletes parcels.
class ParcelManager
{
private:
    struct Node
    {
        Parcel* parcel;
        Node* next;
    };

    Node* head;
    int count;

public:
    ParcelManager();
    ~ParcelManager();

    ParcelManager(const ParcelManager&) = delete;
    ParcelManager& operator=(const ParcelManager&) = delete;

    Parcel* registerParcel(string id, int customerID, string source,
        string destination, float weight, int priority);
    Parcel* searchParcel(string id) const;
    void displayParcels() const;

    bool isEmpty() const;
    int size() const;
};

#endif