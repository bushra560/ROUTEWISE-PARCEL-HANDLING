#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include "Parcel.h"
#include <string>
using namespace std;

// Stores Parcel pointers only. Does not delete parcels.
class HashTable
{
private:
    Parcel** table;
    int capacity;
    int count;
    int collisions;

    int hashFunction(string key) const;

public:
    HashTable(int size = 101);
    ~HashTable();

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    bool insert(Parcel* p);
    Parcel* search(string id) const;
    void display() const;

    int getCollisions() const;
    int size() const;
};

#endif
#pragma once
