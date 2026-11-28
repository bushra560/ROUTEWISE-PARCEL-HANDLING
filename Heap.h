//Declares the Max Heap class for urgent deliveries. It defines functions for inserting and removing urgent parcels.
git add Delivery/Queue.h
git commit -m "Create normal delivery queue"
#ifndef HEAP_H
#define HEAP_H

#include <string>
using namespace std;

class Heap
{
private:
    struct Parcel
    {
        string trackingID;
        int priority;
        long long arrivalOrder;
    };

    Parcel* arr;
    int capacity;
    int count;
    long long nextArrival;

    bool hasHigherPriority(Parcel a, Parcel b) const;
    void swap(Parcel& a, Parcel& b);
    void heapifyUp(int index);
    void heapifyDown(int index);
    void resize();

public:
    Heap();
    ~Heap();

    Heap(const Heap&) = delete;
    Heap& operator=(const Heap&) = delete;

    void enqueue(string id, int priority);
    bool dequeue(string& id, int& priority);
    bool peek(string& id, int& priority);

    bool isEmpty() const;
    int size() const;
    void display() const;
};

#endif
#pragma once
