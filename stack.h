
#ifndef STACK_H 
#define STACK_H

#include <string>
using namespace std;

class Stack
{
public:
    struct Operation
    {
        string trackingID;
        string oldStatus;
        string newStatus;
        string requestType;
        int priority;
    };

private:
    struct Node
    {
        Operation data;
        Node* next;
    };

    Node* top;
    int count;

public:
    Stack();
    ~Stack();

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void push(string id, string oldStatus, string newStatus,
        string requestType, int priority);

    bool pop(Operation& operation);
    bool peek(Operation& operation);

    bool isEmpty() const;
    int size() const;
    void display() const;
};

#endif
