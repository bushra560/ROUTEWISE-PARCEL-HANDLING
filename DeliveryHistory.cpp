
#include "DeliveryHistory.h"
#include <iostream>
using namespace std;

DeliveryHistory::DeliveryHistory()
{
    head = NULL;
    tail = NULL;
    count = 0;
}

DeliveryHistory::~DeliveryHistory()
{
    Node* temp = head;

    while (temp != NULL)
    {
        Node* nextNode = temp->next;

        delete temp;

        temp = nextNode;
    }

    head = NULL;
    tail = NULL;
    count = 0;
}

void DeliveryHistory::addDelivery(string id)
{
    if (searchDelivery(id))
    {
        cout << "This parcel is already in delivery history." << endl;
        return;
    }

    Node* newNode = new Node;

    newNode->trackingID = id;
    newNode->status = "Delivered";
    newNode->next = NULL;
    newNode->previous = NULL;

    if (isEmpty())
    {
        head = newNode;
        tail = newNode;
    }
    else
    {
        newNode->previous = tail;
        tail->next = newNode;
        tail = newNode;
    }

    count++;
}

bool DeliveryHistory::removeDelivery(string id)
{
    Node* temp = head;

    while (temp != NULL)
    {
        if (temp->trackingID == id)
        {
            if (temp == head)
            {
                head = temp->next;
            }
            else
            {
                temp->previous->next = temp->next;
            }

            if (temp == tail)
            {
                tail = temp->previous;
            }
            else
            {
                temp->next->previous = temp->previous;
            }

            delete temp;

            count--;

            return true;
        }

        temp = temp->next;
    }

    return false;
}

bool DeliveryHistory::searchDelivery(string id) const
{
    Node* temp = head;

    while (temp != NULL)
    {
        if (temp->trackingID == id)
        {
            return true;
        }

        temp = temp->next;
    }

    return false;
}

void DeliveryHistory::displayOldestToNewest() const
{
    if (isEmpty())
    {
        cout << "Delivery history is empty." << endl;
        return;
    }

    Node* temp = head;

    while (temp != NULL)
    {
        cout << "Parcel: " << temp->trackingID;
        cout << " | Status: " << temp->status << endl;

        temp = temp->next;
    }
}

void DeliveryHistory::displayNewestToOldest() const
{
    if (isEmpty())
    {
        cout << "Delivery history is empty." << endl;
        return;
    }

    Node* temp = tail;

    while (temp != NULL)
    {
        cout << "Parcel: " << temp->trackingID;
        cout << " | Status: " << temp->status << endl;

        temp = temp->previous;
    }
}

bool DeliveryHistory::isEmpty() const
{
    return head == NULL;
}

int DeliveryHistory::size() const
{
    return count;
}
