
#include "Stack.h"
#include <iostream>
using namespace std;

Stack::Stack()
{
    top = NULL;
    count = 0;
}

Stack::~Stack()
{
    Operation operation;

    while (pop(operation))
    {
    }
}

void Stack::push(string id, string oldStatus, string newStatus,
    string requestType, int priority)
{
    Node* newNode = new Node;

    newNode->data.trackingID = id;
    newNode->data.oldStatus = oldStatus;
    newNode->data.newStatus = newStatus;
    newNode->data.requestType = requestType;
    newNode->data.priority = priority;

    newNode->next = top;

    top = newNode;

    count++;
}

bool Stack::pop(Operation& operation)
{
    if (isEmpty())
    {
        return false;
    }

    Node* temp = top;

    operation = temp->data;

    top = top->next;

    delete temp;

    count--;

    return true;
}

bool Stack::peek(Operation& operation)
{
    if (isEmpty())
    {
        return false;
    }

    operation = top->data;

    return true;
}

bool Stack::isEmpty() const
{
    return top == NULL;
}

int Stack::size() const
{
    return count;
}

void Stack::display() const
{
    if (isEmpty())
    {
        cout << "Undo Stack is empty." << endl;
        return;
    }

    Node* temp = top;

    while (temp != NULL)
    {
        cout << "Parcel: " << temp->data.trackingID << endl;
        cout << "Old Status: " << temp->data.oldStatus << endl;
        cout << "New Status: " << temp->data.newStatus << endl;
        cout << "-------------------" << endl;

        temp = temp->next;
    }
}
