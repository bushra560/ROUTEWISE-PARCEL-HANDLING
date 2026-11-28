//
#ifndef QUEUE_H
#define QUEUE_H

#include <string>
using namespace std;

class Queue
{
private:
    struct Node
    {
        string trackingID;
        Node* next;
    };

    Node* front;
    Node* rear;
    int count;

public:
    Queue();
    ~Queue();

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void enqueue(string id);
    bool dequeue(string& trackingID);
    bool peek(string& trackingID);

    bool isEmpty() const;
    void display() const;
    int size() const;
};

#endif
