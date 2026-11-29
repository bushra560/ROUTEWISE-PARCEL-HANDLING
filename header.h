#pragma once
#include<iostream>
#include <string>
using namespace std;

struct Parcel
{
    string trackingID;
    int customerID;
    string source;
    string destination;
    float weight;
    int priority;
    int arrivalOrder;
    string status;
};
// Stores Parcel pointers only. Does not delete parcels.
class AVL
{
private:
    struct Node
    {
        Parcel* data;
        Node* left;
        Node* right;
        int height;
    };

    Node* root;
    int count;

    int height(Node* node) const;
    int balanceFactor(Node* node) const;
    void updateHeight(Node* node);
    Node* rotateRight(Node* y);
    Node* rotateLeft(Node* x);
    Node* insertHelper(Node* node, Parcel* p, bool& inserted);
    Parcel* searchHelper(Node* node, string id) const;
    void inorderHelper(Node* node) const;
    void destroy(Node* node);

public:
    AVL();
    ~AVL();

    AVL(const AVL&) = delete;
    AVL& operator=(const AVL&) = delete;

    bool insert(Parcel* p);
    Parcel* search(string id) const;
    void inorder() const;
    int getHeight() const;

    bool isEmpty() const;
    int size() const;
};

// Stores Parcel pointers only. Does not delete parcels.
class BST
{
private:
    struct Node
    {
        Parcel* data;
        Node* left;
        Node* right;
    };

    Node* root;
    int count;

    Node* insertHelper(Node* node, Parcel* p, bool& inserted);
    Parcel* searchHelper(Node* node, string id) const;
    void inorderHelper(Node* node) const;
    int heightHelper(Node* node) const;
    void destroy(Node* node);

public:
    BST();
    ~BST();

    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    bool insert(Parcel* p);
    Parcel* search(string id) const;
    void inorder() const;
    int getHeight() const;

    bool isEmpty() const;
    int size() const;
};

struct Customer
{
    int customerID;
    string name;
    string phone;
    string address;
    Customer();
    ~Customer();

};

class CustomerList
{
private:
    struct Node
    {
        Customer data;
        Node* next = nullptr;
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

class Heap
{
private:
    struct Parcel
    {
        string trackingID;
        int priority;
        int arrivalOrder;
    };

    Parcel* arr;
    int capacity;
    int count;
    int nextArrival;

    bool hasHigherPriority(Parcel a, Parcel b) const;
    void swap(Parcel& a, Parcel& b);
    void heapifyUp(int index);
    void heapifyDown(int index);
    void resize();

public:
    Heap();
    ~Heap();

    Heap(const Heap&) = delete;
    Heap& operator=(const Heap&) = delete;

    void enqueue(string id, int priority);
    bool dequeue(string& id, int& priority);
    bool peek(string& id, int& priority);

    bool isEmpty() const;
    int size() const;
    void display() const;
};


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


// Owns all parcel records. Only this class deletes parcels.
class ParcelManager
{
private:
    struct Node
    {
        Parcel* parcel;
        Node* next;
    };

    Node* head;
    int count;

public:
    ParcelManager();
    ~ParcelManager();

    ParcelManager(const ParcelManager&) = delete;
    ParcelManager& operator=(const ParcelManager&) = delete;

    Parcel* registerParcel(string id, int customerID, string source,
        string destination, float weight, int priority);
    Parcel* searchParcel(string id) const;
    void displayParcels() const;

    bool isEmpty() const;
    int size() const;
};

class HashTable
{
private:
    Parcel** table;
    int capacity;
    int count;
    int collisions;

    int hashFunction(string key) const;

public:
    HashTable(int size = 101);
    ~HashTable();

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    bool insert(Parcel* p);
    Parcel* search(string id) const;
    void display() const;

    int getCollisions() const;
    int size() const;
};


const int INF = 1000000000;

class Graph
{
private:

    // =====================================
    // ADJACENCY LIST NODE
    // =====================================

    struct AdjNode
    {
        int dest;
        int weight;
        AdjNode* next;
    };

    // =====================================
    // INTERNAL QUEUE FOR BFS
    // =====================================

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

    // =====================================
    // INTERNAL STACK FOR DFS
    // =====================================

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

    // =====================================
    // GRAPH DATA MEMBERS
    // =====================================

    int capacity;
    int count;

    string* locations;

    AdjNode** adjList;
    int** adjMatrix;

    // =====================================
    // PRIVATE HELPER FUNCTIONS
    // =====================================

    void resize();

    int getLocationIndex(string name) const;

    void printPath(int current, int* parent) const;


public:

    // =====================================
    // CONSTRUCTOR & DESTRUCTOR
    // =====================================

    Graph();
    ~Graph();

    // =====================================
    // LOCATION & ROAD MANAGEMENT
    // =====================================

    bool addLocation(string name);

    bool addRoad(string src, string dest, int distance);

    int size() const;

    bool isEmpty() const;

    // =====================================
    // GRAPH DISPLAYS
    // =====================================

    void displayAdjacencyList() const;

    void displayAdjacencyMatrix() const;

    // =====================================
    // BFS, DFS & REACHABILITY
    // =====================================

    void BFS(string startLocation) const;

    void DFS(string startLocation) const;

    bool isReachable(string src, string dest) const;

    // =====================================
    // DIJKSTRA'S SHORTEST PATH
    // =====================================

    int dijkstra(string src, string dest) const;

    // =====================================
    // PRIM'S MINIMUM SPANNING TREE
    // =====================================

    int primMST() const;
};
void loadDemoData(
    CustomerList& customerList,
    ParcelManager& parcelManager,
    BST& bst,
    AVL& avl,
    HashTable& hashTable,
    Heap& heap,
    Queue& queue,
    Stack& stack,
    DeliveryHistory& deliveryHistory,
    Graph& graph
);


#pragma once
