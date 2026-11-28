#include "HashTable.h"
#include <iostream>
using namespace std;

HashTable::HashTable(int size)
{
    capacity = size;
    count = 0;
    collisions = 0;
    table = new Parcel * [capacity];

    for (int i = 0; i < capacity; i++)
    {
        table[i] = NULL;
    }
}

HashTable::~HashTable()
{
    delete[] table;   // parcels are owned by ParcelManager
    table = NULL;
    count = 0;
}

int HashTable::hashFunction(string key) const
{
    int sum = 0;

    for (int i = 0; i < (int)key.length(); i++)
    {
        sum = (sum * 31 + key[i]) % capacity;
    }

    return sum;
}

bool HashTable::insert(Parcel* p)
{
    if (count == capacity)
    {
        cout << "Hash table is full." << endl;
        return false;
    }

    int index = hashFunction(p->trackingID);

    while (table[index] != NULL)
    {
        if (table[index]->trackingID == p->trackingID)
        {
            cout << "Duplicate tracking ID in hash table." << endl;
            return false;
        }

        cout << "Collision at index " << index << " for " << p->trackingID
            << ". Trying next slot." << endl;
        collisions++;
        index = (index + 1) % capacity;   // linear probing
    }

    table[index] = p;
    count++;
    return true;
}

Parcel* HashTable::search(string id) const
{
    int index = hashFunction(id);
    int steps = 0;

    while (table[index] != NULL && steps < capacity)
    {
        if (table[index]->trackingID == id)
        {
            return table[index];
        }

        index = (index + 1) % capacity;
        steps++;
    }

    return NULL;
}

void HashTable::display() const
{
    for (int i = 0; i < capacity; i++)
    {
        if (table[i] != NULL)
        {
            cout << "Index " << i << ": " << table[i]->trackingID << endl;
        }
    }
}

int HashTable::getCollisions() const
{
    return collisions;
}

int HashTable::size() const
{
    return count;
}
