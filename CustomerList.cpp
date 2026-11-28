#include "CustomerList.h"
#include <iostream>
using namespace std;

CustomerList::CustomerList()
{
    head = NULL;
    count = 0;
}

CustomerList::~CustomerList()
{
    Node* temp = head;

    while (temp != NULL)
    {
        Node* nextNode = temp->next;
        delete temp;
        temp = nextNode;
    }

    head = NULL;
    count = 0;
}

bool CustomerList::insert(Customer c)
{
    if (search(c.customerID) != NULL)
    {
        cout << "Customer ID already exists." << endl;
        return false;
    }

    Node* newNode = new Node;
    newNode->data = c;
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
    cout << "CUSTOMER REGISTERED SUCCESSFULLY!" << endl;
    return true;
}

Customer* CustomerList::search(int id) const
{
    Node* temp = head;

    while (temp != NULL)
    {
        if (temp->data.customerID == id)
        {
            return &(temp->data);
        }
        temp = temp->next;
    }

    return NULL;
}

void CustomerList::display() const
{
    if (isEmpty())
    {
        cout << "No customers registered." << endl;
        return;
    }

    Node* temp = head;

    while (temp != NULL)
    {
        cout << "ID: " << temp->data.customerID;
        cout << " | Name: " << temp->data.name;
        cout << " | Phone: " << temp->data.phone;
        cout << " | Address: " << temp->data.address << endl;
        temp = temp->next;
    }
}

bool CustomerList::isEmpty() const
{
    return head == NULL;
}

int CustomerList::size() const
{
    return count;
}
