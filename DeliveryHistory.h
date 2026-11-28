
#pragma once

#ifndef DELIVERY_HISTORY_H
#define DELIVERY_HISTORY_H

#include <string>
using namespace std;

class DeliveryHistory
{
private:
    struct Node
    {
        string trackingID;
        string status;
        Node* next;
        Node* previous;
    };

    Node* head;
    Node* tail;
    int count;

public:
    DeliveryHistory();
    ~DeliveryHistory();

    DeliveryHistory(const DeliveryHistory&) = delete;
    DeliveryHistory& operator=(const DeliveryHistory&) = delete;

    void addDelivery(string id);
    bool removeDelivery(string id);
    bool searchDelivery(string id) const;

    void displayOldestToNewest() const;
    void displayNewestToOldest() const;

    bool isEmpty() const;
    int size() const;
};

#endif
