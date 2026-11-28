#include "ParcelManager.h"
#include <iostream>
using namespace std;

ParcelManager::ParcelManager()
{
    head = NULL;
    count = 0;
}

ParcelManager::~ParcelManager()
{
    Node* temp = head;

    while (temp != NULL)
    {
        Node* nextNode = temp->next;

        delete temp->parcel;
        delete temp;

        temp = nextNode;
    }

    head = NULL;
    count = 0;
}

Parcel* ParcelManager::registerParcel(string id, int customerID, string source,
                                      string destination, float weight, int priority)
{
    if (searchParcel(id) != NULL)
    {
        cout << "Parcel with this tracking ID already exists." << endl;
        return NULL;
    }

    Parcel* p = new Parcel;
    p->trackingID = id;
    p->customerID = customerID;
    p->source = source;
    p->destination = destination;
    p->weight = weight;
    p->priority = priority;
    p->status = "Pending";

    Node* newNode = new Node;
    newNode->parcel = p;
    newNode->next = NULL;

    if (head == NULL)
    {
        head = newNode;
    }
    else
    {
        Node* temp = head;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    count++;
    cout << "PARCEL REGISTERED SUCCESSFULLY!" << endl;
    return p;
}

Parcel* ParcelManager::searchParcel(string id) const
{
    Node* temp = head;

    while (temp != NULL)
    {
        if (temp->parcel->trackingID == id)
        {
            return temp->parcel;
        }
        temp = temp->next;
    }

    return NULL;
}

void ParcelManager::displayParcels() const
{
    if (isEmpty())
    {
        cout << "No parcels registered." << endl;
        return;
    }

    Node* temp = head;

    while (temp != NULL)
    {
        Parcel* p = temp->parcel;
        cout << "Tracking ID: " << p->trackingID << endl;
        cout << "Customer ID: " << p->customerID << endl;
        cout << "Source: " << p->source << endl;
        cout << "Destination: " << p->destination << endl;
        cout << "Weight: " << p->weight << " kg" << endl;
        cout << "Priority: " << p->priority << endl;
        cout << "Status: " << p->status << endl;
        cout << "-------------------------" << endl;
        temp = temp->next;
    }
}

bool ParcelManager::isEmpty() const
{
    return head == NULL;
}

int ParcelManager::size() const
{
    return count;
}
