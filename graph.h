#ifndef GRAPH_H
#define GRAPH_H

#include <string>
using namespace std;

const int INF = 1000000000;

class Graph
{
private:
    struct AdjNode
    {
        int dest;
        int weight;
        AdjNode* next;
    };

    class IntQueue
    {
    private:
        int* arr;
        int front;
        int rear;
        int capacity;

    public:
        IntQueue(int cap);
        ~IntQueue();
        void enqueue(int val);
        bool dequeue(int& val);
        bool isEmpty() const;
    };

    class IntStack
    {
    private:
        int* arr;
        int top;
        int capacity;

    public:
        IntStack(int cap);
        ~IntStack();
        void push(int val);
        bool pop(int& val);
        int peek() const;
        bool isEmpty() const;
    };

    int capacity;
    int count;
    string* locations;
    AdjNode** adjList;
    int** adjMatrix;

    void resize();
    int getLocationIndex(string name) const;
    void printPath(int current, int* parent) const;

public:
    Graph();
    ~Graph();

    bool addLocation(string name);
    bool addRoad(string src, string dest, int distance);
    int size() const;
    bool isEmpty() const;

    void displayAdjacencyList() const;
    void displayAdjacencyMatrix() const;

    void BFS(string startLocation) const;
    void DFS(string startLocation) const;
    bool isReachable(string src, string dest) const;

    int dijkstra(string src, string dest) const;
    int primMST() const;
};

#endif