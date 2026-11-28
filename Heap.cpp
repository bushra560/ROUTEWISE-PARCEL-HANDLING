
#include "Heap.h"
#include <iostream>
using namespace std;

Heap::Heap()
{
    capacity = 5;
    count = 0;
    nextArrival = 0;

    arr = new Parcel[capacity];
}

Heap::~Heap()
{
    delete[] arr;
}

bool Heap::hasHigherPriority(Parcel a, Parcel b) const
{
    if (a.priority > b.priority)
    {
        return true;
    }

    if (a.priority == b.priority)
    {
        if (a.arrivalOrder < b.arrivalOrder)
        {
            return true;
        }
    }

    return false;
}

void Heap::swap(Parcel& a, Parcel& b)
{
    Parcel temp = a;
    a = b;
    b = temp;
}

void Heap::resize()
{
    int newCapacity = capacity * 2;

    Parcel* newArr = new Parcel[newCapacity];

    for (int i = 0; i < count; i++)
    {
        newArr[i] = arr[i];
    }

    delete[] arr;

    arr = newArr;
    capacity = newCapacity;
}

void Heap::heapifyUp(int index)
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;

        if (hasHigherPriority(arr[index], arr[parent]))
        {
            swap(arr[index], arr[parent]);
            index = parent;
        }
        else
        {
            break;
        }
    }
}

void Heap::heapifyDown(int index)
{
    while (true)
    {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int highest = index;

        if (left < count &&
            hasHigherPriority(arr[left], arr[highest]))
        {
            highest = left;
        }

        if (right < count &&
            hasHigherPriority(arr[right], arr[highest]))
        {
            highest = right;
        }

        if (highest != index)
        {
            swap(arr[index], arr[highest]);
            index = highest;
        }
        else
        {
            break;
        }
    }
}

void Heap::enqueue(string id, int priority)
{
    if (count == capacity)
    {
        resize();
    }

    arr[count].trackingID = id;
    arr[count].priority = priority;
    arr[count].arrivalOrder = nextArrival;

    nextArrival++;

    heapifyUp(count);

    count++;
}

bool Heap::dequeue(string& id, int& priority)
{
    if (isEmpty())
    {
        return false;
    }

    id = arr[0].trackingID;
    priority = arr[0].priority;

    arr[0] = arr[count - 1];

    count--;

    if (count > 0)
    {
        heapifyDown(0);
    }

    return true;
}

bool Heap::peek(string& id, int& priority)
{
    if (isEmpty())
    {
        return false;
    }

    id = arr[0].trackingID;
    priority = arr[0].priority;

    return true;
}

bool Heap::isEmpty() const
{
    return count == 0;
}

int Heap::size() const
{
    return count;
}

void Heap::display() const
{
    if (isEmpty())
    {
        cout << "Heap is empty." << endl;
        return;
    }

    for (int i = 0; i < count; i++)
    {
        cout << "Parcel: " << arr[i].trackingID;
        cout << " | Priority: " << arr[i].priority << endl;
    }
}
