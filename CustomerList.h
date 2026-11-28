#ifndef CUSTOMER_LIST_H
#define CUSTOMER_LIST_H

#include "Customer.h"

class CustomerList
{
private:
    struct Node
    {
        Customer data;
        Node* next;
    };

    Node* head;
    int count;

public:
    CustomerList();
    ~CustomerList();

    CustomerList(const CustomerList&) = delete;
    CustomerList& operator=(const CustomerList&) = delete;

    bool insert(Customer c);
    Customer* search(int id) const;
    void display() const;

    bool isEmpty() const;
    int size() const;
};

#endif
