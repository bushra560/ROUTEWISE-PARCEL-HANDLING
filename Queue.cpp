
#include "Queue.h"
#include <iostream>
using namespace std;

Queue::Queue()
{
    front = NULL;
    rear = NULL;
    count = 0;
}

Queue::~Queue()
{
    string id;

    while (dequeue(id))
    {
    }
}

void Queue::enqueue(string id)
{
    Node* newNode = new Node;

    newNode->trackingID = id;
    newNode->next = NULL;

    if (isEmpty())
    {
        front = newNode;
        rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }

    count++;
}

bool Queue::dequeue(string& trackingID)
{
    if (isEmpty())
    {
        return false;
    }

    Node* temp = front;

    trackingID = temp->trackingID;

    front = front->next;

    delete temp;

    count--;

    if (front == NULL)
    {
        rear = NULL;
    }

    return true;
}

bool Queue::peek(string& trackingID)
{
    if (isEmpty())
    {
        return false;
    }

    trackingID = front->trackingID;

    return true;
}

bool Queue::isEmpty() const
{
    return front == NULL;
}

void Queue::display() const
{
    if (isEmpty())
    {
        cout << "Queue is empty." << endl;
        return;
    }

    Node* temp = front;

    while (temp != NULL)
    {
        cout << temp->trackingID << endl;
        temp = temp->next;
    }
}

int Queue::size() const
{
    return count;
}
