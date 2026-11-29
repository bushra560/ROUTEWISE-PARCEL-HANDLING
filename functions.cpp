#include "header.h"
using namespace std;


// ==========================================
// INTERNAL QUEUE FOR BFS
// ==========================================
Graph::IntQueue::IntQueue(int cap)
{
    capacity = cap + 1;
    arr = new int[capacity];
    front = 0;
    rear = 0;
}

Graph::IntQueue::~IntQueue()
{
    delete[] arr;
}

void Graph::IntQueue::enqueue(int val)
{
    if (rear < capacity)
    {
        arr[rear] = val;
        rear++;
    }
}

bool Graph::IntQueue::dequeue(int& val)
{
    if (isEmpty())
    {
        return false;
    }

    val = arr[front];
    front++;
    return true;
}

bool Graph::IntQueue::isEmpty() const
{
    return front == rear;
}

// ==========================================
// INTERNAL STACK FOR DFS
// ==========================================
Graph::IntStack::IntStack(int cap)
{
    capacity = cap + 1;
    arr = new int[capacity];
    top = -1;
}

Graph::IntStack::~IntStack()
{
    delete[] arr;
}

void Graph::IntStack::push(int val)
{
    if (top + 1 < capacity)
    {
        top++;
        arr[top] = val;
    }
}

bool Graph::IntStack::pop(int& val)
{
    if (isEmpty())
    {
        return false;
    }

    val = arr[top];
    top--;
    return true;
}

int Graph::IntStack::peek() const
{
    if (isEmpty())
    {
        return -1;
    }
    return arr[top];
}

bool Graph::IntStack::isEmpty() const
{
    return top == -1;
}

// ==========================================
// GRAPH CONSTRUCTOR & DESTRUCTOR
// ==========================================
Graph::Graph()
{
    capacity = 8;
    count = 0;

    locations = new string[capacity];
    adjList = new AdjNode * [capacity];
    adjMatrix = new int* [capacity];

    for (int i = 0; i < capacity; i++)
    {
        adjList[i] = NULL;
        adjMatrix[i] = new int[capacity];

        for (int j = 0; j < capacity; j++)
        {
            if (i == j)
            {
                adjMatrix[i][j] = 0;
            }
            else
            {
                adjMatrix[i][j] = INF;
            }
        }
    }
}

Graph::~Graph()
{
    for (int i = 0; i < count; i++)
    {
        AdjNode* temp = adjList[i];
        while (temp != NULL)
        {
            AdjNode* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
    }
    delete[] adjList;

    for (int i = 0; i < capacity; i++)
    {
        delete[] adjMatrix[i];
    }
    delete[] adjMatrix;
    delete[] locations;

    count = 0;
}

// ==========================================
// PRIVATE HELPERS
// ==========================================
void Graph::resize()
{
    int newCapacity = capacity * 2;

    string* newLocations = new string[newCapacity];
    AdjNode** newAdjList = new AdjNode * [newCapacity];
    int** newAdjMatrix = new int* [newCapacity];

    for (int i = 0; i < newCapacity; i++)
    {
        if (i < count)
        {
            newLocations[i] = locations[i];
            newAdjList[i] = adjList[i];
        }
        else
        {
            newAdjList[i] = NULL;
        }

        newAdjMatrix[i] = new int[newCapacity];
        for (int j = 0; j < newCapacity; j++)
        {
            if (i < capacity && j < capacity)
            {
                newAdjMatrix[i][j] = adjMatrix[i][j];
            }
            else if (i == j)
            {
                newAdjMatrix[i][j] = 0;
            }
            else
            {
                newAdjMatrix[i][j] = INF;
            }
        }
    }

    for (int i = 0; i < capacity; i++)
    {
        delete[] adjMatrix[i];
    }
    delete[] adjMatrix;
    delete[] adjList;
    delete[] locations;

    locations = newLocations;
    adjList = newAdjList;
    adjMatrix = newAdjMatrix;
    capacity = newCapacity;
}

int Graph::getLocationIndex(string name) const
{
    for (int i = 0; i < count; i++)
    {
        if (locations[i] == name)
        {
            return i;
        }
    }

    return -1;
}

void Graph::printPath(int current, int* parent) const
{
    if (parent[current] == -1)
    {
        cout << locations[current] << endl;
        return;
    }

    printPath(parent[current], parent);
    cout << "   |" << endl;
    cout << locations[current] << endl;
}

// ==========================================
// LOCATION & ROAD MANAGEMENT
// ==========================================
bool Graph::addLocation(string name)
{
    if (getLocationIndex(name) != -1)
    {
        cout << "Location already exists in network." << endl;
        return false;
    }

    if (count == capacity)
    {
        resize();
    }

    locations[count] = name;
    adjList[count] = NULL;
    count++;

    cout << "LOCATION ADDED SUCCESSFULLY!" << endl;
    return true;
}

bool Graph::addRoad(string src, string dest, int distance)
{
    if (distance <= 0)
    {
        cout << "Road distance must be greater than 0." << endl;
        return false;
    }

    int u = getLocationIndex(src);
    int v = getLocationIndex(dest);

    if (u == -1 || v == -1)
    {
        cout << "One or both locations do not exist." << endl;
        return false;
    }

    if (u == v)
    {
        cout << "Source and destination cannot be the same." << endl;
        return false;
    }

    // 1. Update Adjacency Matrix (undirected)
    if (distance < adjMatrix[u][v])
    {
        adjMatrix[u][v] = distance;
        adjMatrix[v][u] = distance;
    }

    // 2. Update Adjacency List (u -> v)
    AdjNode* temp = adjList[u];
    bool found = false;
    while (temp != NULL)
    {
        if (temp->dest == v)
        {
            if (distance < temp->weight)
            {
                temp->weight = distance;
            }
            found = true;
            break;
        }
        temp = temp->next;
    }

    if (!found)
    {
        AdjNode* newNodeU = new AdjNode;
        newNodeU->dest = v;
        newNodeU->weight = distance;
        newNodeU->next = adjList[u];
        adjList[u] = newNodeU;
    }

    // 3. Update Adjacency List (v -> u)
    temp = adjList[v];
    found = false;
    while (temp != NULL)
    {
        if (temp->dest == u)
        {
            if (distance < temp->weight)
            {
                temp->weight = distance;
            }
            found = true;
            break;
        }
        temp = temp->next;
    }

    if (!found)
    {
        AdjNode* newNodeV = new AdjNode;
        newNodeV->dest = u;
        newNodeV->weight = distance;
        newNodeV->next = adjList[v];
        adjList[v] = newNodeV;
    }

    cout << "ROAD ADDED SUCCESSFULLY!" << endl;
    return true;
}

int Graph::size() const
{
    return count;
}

bool Graph::isEmpty() const
{
    return count == 0;
}

// ==========================================
// GRAPH DISPLAYS
// ==========================================
void Graph::displayAdjacencyList() const
{
    if (isEmpty())
    {
        cout << "City network is empty." << endl;
        return;
    }

    cout << "=== ADJACENCY LIST ===" << endl;
    for (int i = 0; i < count; i++)
    {
        cout << locations[i] << " -> ";
        AdjNode* temp = adjList[i];

        if (temp == NULL)
        {
            cout << "No roads";
        }

        while (temp != NULL)
        {
            cout << locations[temp->dest] << " (" << temp->weight << " km)";
            if (temp->next != NULL)
            {
                cout << " -> ";
            }
            temp = temp->next;
        }
        cout << endl;
    }
}

void Graph::displayAdjacencyMatrix() const
{
    if (isEmpty())
    {
        cout << "City network is empty." << endl;
        return;
    }

    cout << "=== ADJACENCY MATRIX (km) ===" << endl;
    for (int i = 0; i < count; i++)
    {
        cout << "[" << i << "] " << locations[i] << "  ";
    }
    cout << endl << endl << "\t";

    for (int j = 0; j < count; j++)
    {
        cout << "[" << j << "]\t";
    }
    cout << endl;

    for (int i = 0; i < count; i++)
    {
        cout << "[" << i << "]\t";
        for (int j = 0; j < count; j++)
        {
            if (adjMatrix[i][j] == INF)
            {
                cout << "INF\t";
            }
            else
            {
                cout << adjMatrix[i][j] << "\t";
            }
        }
        cout << endl;
    }
}

// ==========================================
// BFS, DFS & REACHABILITY
// ==========================================
void Graph::BFS(string startLocation) const
{
    int start = getLocationIndex(startLocation);
    if (start == -1)
    {
        cout << "Location not found in network." << endl;
        return;
    }

    bool* visited = new bool[count];
    for (int i = 0; i < count; i++)
    {
        visited[i] = false;
    }

    IntQueue q(count * count);
    visited[start] = true;
    q.enqueue(start);

    cout << "BFS Traversal: ";
    bool first = true;
    int u;

    while (q.dequeue(u))
    {
        if (!first)
        {
            cout << " -> ";
        }
        cout << locations[u];
        first = false;

        AdjNode* temp = adjList[u];
        while (temp != NULL)
        {
            int v = temp->dest;
            if (!visited[v])
            {
                visited[v] = true;
                q.enqueue(v);
            }
            temp = temp->next;
        }
    }
    cout << endl;

    delete[] visited;
}

void Graph::DFS(string startLocation) const
{
    int start = getLocationIndex(startLocation);
    if (start == -1)
    {
        cout << "Location not found in network." << endl;
        return;
    }

    bool* visited = new bool[count];
    for (int i = 0; i < count; i++)
    {
        visited[i] = false;
    }

    IntStack st(count);

    // Push and mark the starting location
    visited[start] = true;
    st.push(start);
    cout << "DFS Traversal: " << locations[start];

    while (!st.isEmpty())
    {
        int current = st.peek();
        bool foundUnvisited = false;

        // Find the first unvisited neighbor using adjMatrix
        for (int i = 0; i < count; i++)
        {
            if (adjMatrix[current][i] != INF && adjMatrix[current][i] > 0 && !visited[i])
            {
                visited[i] = true;
                st.push(i);
                cout << " -> " << locations[i];
                foundUnvisited = true;
                break; // Move deeper immediately to the newly pushed node
            }
        }

        // Backtrack by popping if all neighbors of current are visited
        if (!foundUnvisited)
        {
            //We intentionally ignoring what gets stored in it
            int dummy;
            st.pop(dummy);
        }
    }
    cout << endl;

    delete[] visited;
}

bool Graph::isReachable(string src, string dest) const
{
    int uStart = getLocationIndex(src);
    int vTarget = getLocationIndex(dest);

    if (uStart == -1 || vTarget == -1)
    {
        return false;
    }

    if (uStart == vTarget)
    {
        return true;
    }

    bool* visited = new bool[count];
    for (int i = 0; i < count; i++)
    {
        visited[i] = false;
    }

    IntQueue q(count * count);
    visited[uStart] = true;
    q.enqueue(uStart);

    bool found = false;
    int u;

    while (q.dequeue(u))
    {
        if (u == vTarget)
        {
            found = true;
            break;
        }

        AdjNode* temp = adjList[u];
        while (temp != NULL)
        {
            int v = temp->dest;
            if (!visited[v])
            {
                visited[v] = true;
                q.enqueue(v);
            }
            temp = temp->next;
        }
    }

    delete[] visited;
    return found;
}

// ==========================================
// DIJKSTRA'S SHORTEST PATH
// ==========================================
int Graph::dijkstra(string src, string dest) const
{
    int start = getLocationIndex(src);
    int end = getLocationIndex(dest);

    if (start == -1 || end == -1)
    {
        cout << "Invalid source or destination location." << endl;
        return -1;
    }

    int* dist = new int[count];
    int* parent = new int[count];
    bool* visited = new bool[count];

    for (int i = 0; i < count; i++)
    {
        dist[i] = INF;
        parent[i] = -1;
        visited[i] = false;
    }

    dist[start] = 0;

    for (int step = 0; step < count - 1; step++)
    {
        int u = -1;
        int minDist = INF;

        for (int v = 0; v < count; v++)
        {
            if (!visited[v] && dist[v] < minDist)
            {
                minDist = dist[v];
                u = v;
            }
        }

        if (u == -1 || u == end)
        {
            break;
        }

        visited[u] = true;

        AdjNode* temp = adjList[u];
        while (temp != NULL)
        {
            int v = temp->dest;
            int w = temp->weight;

            if (!visited[v] && dist[u] != INF && dist[u] + w < dist[v])
            {
                dist[v] = dist[u] + w;
                parent[v] = u;
            }
            temp = temp->next;
        }
    }

    int totalDistance = dist[end];

    cout << "SHORTEST DELIVERY ROUTE" << endl << endl;
    cout << "Source: " << locations[start] << endl;
    cout << "Destination: " << locations[end] << endl << endl;

    if (totalDistance == INF)
    {
        cout << "No route available between these locations." << endl;
        totalDistance = -1;
    }
    else
    {
        cout << "Recommended Route:" << endl << endl;
        printPath(end, parent);
        cout << endl << "Total Distance: " << totalDistance << " km" << endl;
    }

    delete[] dist;
    delete[] parent;
    delete[] visited;

    return totalDistance;
}

// ==========================================
// PRIM'S MINIMUM SPANNING TREE (MST)
// ==========================================
int Graph::primMST() const
{
    if (isEmpty())
    {
        cout << "City network is empty." << endl;
        return 0;
    }

    int* key = new int[count];
    int* parent = new int[count];
    bool* inMST = new bool[count];

    for (int i = 0; i < count; i++)
    {
        key[i] = INF;
        parent[i] = -1;
        inMST[i] = false;
    }

    key[0] = 0;

    for (int step = 0; step < count - 1; step++)
    {
        int u = -1;
        int minKey = INF;

        for (int v = 0; v < count; v++)
        {
            if (!inMST[v] && key[v] < minKey)
            {
                minKey = key[v];
                u = v;
            }
        }

        if (u == -1)
        {
            break;
        }

        inMST[u] = true;

        AdjNode* temp = adjList[u];
        while (temp != NULL)
        {
            int v = temp->dest;
            int w = temp->weight;

            if (!inMST[v] && w < key[v])
            {
                key[v] = w;
                parent[v] = u;
            }
            temp = temp->next;
        }
    }

    cout << "MINIMUM SPANNING TREE" << endl << endl;
    int totalCost = 0;
    int edgeCount = 0;

    for (int i = 1; i < count; i++)
    {
        if (parent[i] != -1)
        {
            cout << locations[parent[i]] << " - " << locations[i]
                << " : " << key[i] << " km" << endl;
            totalCost += key[i];
            edgeCount++;
        }
    }

    if (edgeCount < count - 1)
    {
        cout << "Note: Some locations are disconnected from the main network." << endl;
    }

    cout << endl << "Total Network Cost: " << totalCost << " km" << endl;

    delete[] key;
    delete[] parent;
    delete[] inMST;

    return totalCost;
}


HashTable::HashTable(int size)
{
    capacity = size;
    count = 0;
    collisions = 0;
    table = new Parcel * [capacity];

    for (int i = 0; i < capacity; i++)
    {
        table[i] = NULL;
    }
}

HashTable::~HashTable()
{
    delete[] table;   // parcels are owned by ParcelManager
    table = NULL;
    count = 0;
}

// Computes a polynomial rolling hash (base 31) modulo table capacity to map a tracking ID to an initial bucket index.
int HashTable::hashFunction(string key) const
{
    int sum = 0;

    for (int i = 0; i < (int)key.length(); i++)
    {
        sum = (sum * 31 + key[i]) % capacity;
    }

    return sum;
}

// Inserts a Parcel pointer using linear probing on collisions, rejecting full tables or duplicate tracking IDs.
bool HashTable::insert(Parcel* p)
{
    if (count == capacity)
    {
        cout << "Hash table is full." << endl;
        return false;
    }

    int index = hashFunction(p->trackingID);

    while (table[index] != NULL)
    {
        if (table[index]->trackingID == p->trackingID)
        {
            cout << "Duplicate tracking ID in hash table." << endl;
            return false;
        }

        cout << "Collision at index " << index << " for " << p->trackingID
            << ". Trying next slot." << endl;
        collisions++;
        index = (index + 1) % capacity;   // linear probing
    }

    table[index] = p;
    count++;
    return true;
}

// Probes slots linearly starting from the hashed index up to table capacity to locate the requested tracking ID.
Parcel* HashTable::search(string id) const
{
    int index = hashFunction(id);
    int steps = 0;

    while (table[index] != NULL && steps < capacity)
    {
        if (table[index]->trackingID == id)
        {
            return table[index];
        }

        index = (index + 1) % capacity;
        steps++;
    }

    return NULL;
}

void HashTable::display() const
{
    for (int i = 0; i < capacity; i++)
    {
        if (table[i] != NULL)
        {
            cout << "Index " << i << ": " << table[i]->trackingID << endl;
        }
    }
}

int HashTable::getCollisions() const
{
    return collisions;
}

int HashTable::size() const
{
    return count;
}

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

// Creates a new Parcel and appends a node to the ParcelManager linked list after checking duplicate tracking IDs.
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
// Traverses the ParcelManager linked list sequentially to find and return the matching Parcel pointer, or NULL if absent.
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

// Prints details for every registered parcel in the linked list, or a message when no parcels are stored.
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

Heap::Heap()
{
    capacity = 5;
    count = 0;
    nextArrival = 0;

    arr = new Parcel[capacity];
}

Heap::~Heap()
{
    delete[] arr;
}

bool Heap::hasHigherPriority(Parcel a, Parcel b) const
{
    if (a.priority > b.priority)
    {
        return true;
    }

    if (a.priority == b.priority)
    {
        if (a.arrivalOrder < b.arrivalOrder)
        {
            return true;
        }
    }

    return false;
}

void Heap::swap(Parcel& a, Parcel& b)
{
    Parcel temp = a;
    a = b;
    b = temp;
}

void Heap::resize()
{
    int newCapacity = capacity * 2;

    Parcel* newArr = new Parcel[newCapacity];

    for (int i = 0; i < count; i++)
    {
        newArr[i] = arr[i];
    }

    delete[] arr;

    arr = newArr;
    capacity = newCapacity;
}

void Heap::heapifyUp(int index)
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;

        if (hasHigherPriority(arr[index], arr[parent]))
        {
            swap(arr[index], arr[parent]);
            index = parent;
        }
        else
        {
            break;
        }
    }
}

void Heap::heapifyDown(int index)
{
    while (true)
    {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int highest = index;

        if (left < count &&
            hasHigherPriority(arr[left], arr[highest]))
        {
            highest = left;
        }

        if (right < count &&
            hasHigherPriority(arr[right], arr[highest]))
        {
            highest = right;
        }

        if (highest != index)
        {
            swap(arr[index], arr[highest]);
            index = highest;
        }
        else
        {
            break;
        }
    }
}

void Heap::enqueue(string id, int priority)
{
    if (count == capacity)
    {
        resize();
    }

    arr[count].trackingID = id;
    arr[count].priority = priority;
    arr[count].arrivalOrder = nextArrival;

    nextArrival++;

    heapifyUp(count);

    count++;
}

bool Heap::dequeue(string& id, int& priority)
{
    if (isEmpty())
    {
        return false;
    }

    id = arr[0].trackingID;
    priority = arr[0].priority;

    arr[0] = arr[count - 1];

    count--;

    if (count > 0)
    {
        heapifyDown(0);
    }

    return true;
}

bool Heap::peek(string& id, int& priority)
{
    if (isEmpty())
    {
        return false;
    }

    id = arr[0].trackingID;
    priority = arr[0].priority;

    return true;
}

bool Heap::isEmpty() const
{
    return count == 0;
}

int Heap::size() const
{
    return count;
}

void Heap::display() const
{
    if (isEmpty())
    {
        cout << "Heap is empty." << endl;
        return;
    }

    for (int i = 0; i < count; i++)
    {
        cout << "Parcel: " << arr[i].trackingID;
        cout << " | Priority: " << arr[i].priority << endl;
    }
}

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

BST::BST()
{
    root = NULL;
    count = 0;
}

BST::~BST()
{
    destroy(root);
    root = NULL;
    count = 0;
}

void BST::destroy(Node* node)
{
    if (node == NULL)
    {
        return;
    }

    destroy(node->left);
    destroy(node->right);
    delete node;   // only the node, not the parcel
}

BST::Node* BST::insertHelper(Node* node, Parcel* p, bool& inserted)
{
    if (node == NULL)
    {
        Node* newNode = new Node;
        newNode->data = p;
        newNode->left = NULL;
        newNode->right = NULL;
        inserted = true;
        return newNode;
    }

    if (p->trackingID < node->data->trackingID)
    {
        node->left = insertHelper(node->left, p, inserted);
    }
    else if (p->trackingID > node->data->trackingID)
    {
        node->right = insertHelper(node->right, p, inserted);
    }

    return node;
}

bool BST::insert(Parcel* p)
{
    bool inserted = false;
    root = insertHelper(root, p, inserted);

    if (inserted)
    {
        count++;
    }
    else
    {
        cout << "Duplicate tracking ID in BST." << endl;
    }

    return inserted;
}

Parcel* BST::searchHelper(Node* node, string id) const
{
    if (node == NULL)
    {
        return NULL;
    }

    if (id == node->data->trackingID)
    {
        return node->data;
    }

    if (id < node->data->trackingID)
    {
        return searchHelper(node->left, id);
    }

    return searchHelper(node->right, id);
}

Parcel* BST::search(string id) const
{
    return searchHelper(root, id);
}

void BST::inorderHelper(Node* node) const
{
    if (node == NULL)
    {
        return;
    }

    inorderHelper(node->left);
    cout << "Parcel: " << node->data->trackingID
        << " | Status: " << node->data->status << endl;
    inorderHelper(node->right);
}

void BST::inorder() const
{
    if (isEmpty())
    {
        cout << "BST is empty." << endl;
        return;
    }

    inorderHelper(root);
}

int BST::heightHelper(Node* node) const
{
    if (node == NULL)
    {
        return 0;
    }

    int leftHeight = heightHelper(node->left);
    int rightHeight = heightHelper(node->right);

    if (leftHeight > rightHeight)
    {
        return leftHeight + 1;
    }

    return rightHeight + 1;
}

int BST::getHeight() const
{
    return heightHelper(root);
}

bool BST::isEmpty() const
{
    return root == NULL;
}

int BST::size() const
{
    return count;
}

AVL::AVL()
{
    root = NULL;
    count = 0;
}

AVL::~AVL()
{
    destroy(root);
    root = NULL;
    count = 0;
}

void AVL::destroy(Node* node)
{
    if (node == NULL)
    {
        return;
    }

    destroy(node->left);
    destroy(node->right);
    delete node;   // only the node, not the parcel
}

int AVL::height(Node* node) const
{
    if (node == NULL)
    {
        return 0;
    }

    return node->height;
}

int AVL::balanceFactor(Node* node) const
{
    if (node == NULL)
    {
        return 0;
    }

    return height(node->left) - height(node->right);
}

void AVL::updateHeight(Node* node)
{
    int leftHeight = height(node->left);
    int rightHeight = height(node->right);

    if (leftHeight > rightHeight)
    {
        node->height = leftHeight + 1;
    }
    else
    {
        node->height = rightHeight + 1;
    }
}

AVL::Node* AVL::rotateRight(Node* y)
{
    Node* x = y->left;
    Node* middle = x->right;

    x->right = y;
    y->left = middle;

    updateHeight(y);
    updateHeight(x);

    cout << "Right rotation performed." << endl;
    return x;
}

AVL::Node* AVL::rotateLeft(Node* x)
{
    Node* y = x->right;
    Node* middle = y->left;

    y->left = x;
    x->right = middle;

    updateHeight(x);
    updateHeight(y);

    cout << "Left rotation performed." << endl;
    return y;
}

AVL::Node* AVL::insertHelper(Node* node, Parcel* p, bool& inserted)
{
    if (node == NULL)
    {
        Node* newNode = new Node;
        newNode->data = p;
        newNode->left = NULL;
        newNode->right = NULL;
        newNode->height = 1;
        inserted = true;
        return newNode;
    }

    if (p->trackingID < node->data->trackingID)
    {
        node->left = insertHelper(node->left, p, inserted);
    }
    else if (p->trackingID > node->data->trackingID)
    {
        node->right = insertHelper(node->right, p, inserted);
    }
    else
    {
        return node;   // duplicate
    }

    updateHeight(node);

    int balance = balanceFactor(node);

    // Left Left
    if (balance > 1 && p->trackingID < node->left->data->trackingID)
    {
        return rotateRight(node);
    }

    // Right Right
    if (balance < -1 && p->trackingID > node->right->data->trackingID)
    {
        return rotateLeft(node);
    }

    // Left Right
    if (balance > 1 && p->trackingID > node->left->data->trackingID)
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    // Right Left
    if (balance < -1 && p->trackingID < node->right->data->trackingID)
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

bool AVL::insert(Parcel* p)
{
    bool inserted = false;
    root = insertHelper(root, p, inserted);

    if (inserted)
    {
        count++;
    }
    else
    {
        cout << "Duplicate tracking ID in AVL." << endl;
    }

    return inserted;
}

Parcel* AVL::searchHelper(Node* node, string id) const
{
    if (node == NULL)
    {
        return NULL;
    }

    if (id == node->data->trackingID)
    {
        return node->data;
    }

    if (id < node->data->trackingID)
    {
        return searchHelper(node->left, id);
    }

    return searchHelper(node->right, id);
}

Parcel* AVL::search(string id) const
{
    return searchHelper(root, id);
}

void AVL::inorderHelper(Node* node) const
{
    if (node == NULL)
    {
        return;
    }

    inorderHelper(node->left);
    cout << "Parcel: " << node->data->trackingID
        << " | Status: " << node->data->status << endl;
    inorderHelper(node->right);
}

void AVL::inorder() const
{
    if (isEmpty())
    {
        cout << "AVL is empty." << endl;
        return;
    }

    inorderHelper(root);
}

int AVL::getHeight() const
{
    return height(root);
}

bool AVL::isEmpty() const
{
    return root == NULL;
}

int AVL::size() const
{
    return count;
}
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
        cout << "Customer already exists." << endl;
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
    return true;
}

Customer* CustomerList::search(int id) const
{
    Node* temp = head;

    while (temp != NULL)
    {
        if (temp->data.customerID == id)
        {
            return &temp->data;
        }

        temp = temp->next;
    }

    return NULL;
}

bool CustomerList::isEmpty() const
{
    return head == NULL;
}

int CustomerList::size() const
{
    return count;
}
Customer::Customer()
{
    customerID = 0;
}

Customer::~Customer()
{
}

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
)
{
    cout << "\nLoading demonstration dataset...\n";

    // =====================================
    // 1. INSERT CUSTOMERS
    // =====================================

    Customer customers[12];

    for (int i = 0; i < 12; i++)
    {
        customers[i].customerID = 1001 + i;
        customers[i].name = "Customer" + to_string(i + 1);
        customers[i].phone = "03000000000";
        customers[i].address = "Address" + to_string(i + 1);

        customerList.insert(customers[i]);
    }

    // =====================================
    // 2. ADD CITY LOCATIONS
    // =====================================

    string locations[] =
    {
        "Islamabad",
        "Rawalpindi",
        "Lahore",
        "Peshawar",
        "Multan",
        "Faisalabad",
        "Karachi",
        "Quetta",
        "Sialkot",
        "Gujranwala",
        "Abbottabad",
        "Murree"
    };

    for (int i = 0; i < 12; i++)
    {
        graph.addLocation(locations[i]);
    }

    // =====================================
    // 3. ADD ROADS BETWEEN LOCATIONS
    // =====================================

    graph.addRoad("Islamabad", "Rawalpindi", 20);
    graph.addRoad("Islamabad", "Peshawar", 180);
    graph.addRoad("Islamabad", "Lahore", 375);
    graph.addRoad("Islamabad", "Abbottabad", 120);
    graph.addRoad("Islamabad", "Murree", 65);

    graph.addRoad("Rawalpindi", "Lahore", 370);
    graph.addRoad("Rawalpindi", "Abbottabad", 110);

    graph.addRoad("Lahore", "Faisalabad", 180);
    graph.addRoad("Lahore", "Multan", 340);
    graph.addRoad("Lahore", "Gujranwala", 80);
    graph.addRoad("Lahore", "Sialkot", 125);

    graph.addRoad("Peshawar", "Abbottabad", 190);
    graph.addRoad("Peshawar", "Quetta", 650);

    graph.addRoad("Faisalabad", "Multan", 240);
    graph.addRoad("Faisalabad", "Gujranwala", 180);

    graph.addRoad("Multan", "Karachi", 880);
    graph.addRoad("Quetta", "Karachi", 690);
    graph.addRoad("Sialkot", "Gujranwala", 55);

    // =====================================
    // 4. INSERT PARCELS
    // =====================================

    int priorities[20] =
    {
        1, 5, 2, 5, 1,
        3, 1, 5, 2, 4,
        1, 5, 2, 3, 1,
        5, 2, 4, 1, 5
    };

    string sources[20] =
    {
        "Islamabad", "Lahore", "Peshawar", "Karachi",
        "Rawalpindi", "Multan", "Faisalabad", "Quetta",
        "Sialkot", "Islamabad", "Lahore", "Peshawar",
        "Abbottabad", "Karachi", "Murree", "Multan",
        "Gujranwala", "Rawalpindi", "Faisalabad", "Quetta"
    };

    string destinations[20] =
    {
        "Lahore", "Islamabad", "Rawalpindi", "Quetta",
        "Peshawar", "Karachi", "Multan", "Lahore",
        "Gujranwala", "Murree", "Sialkot", "Abbottabad",
        "Islamabad", "Multan", "Rawalpindi", "Karachi",
        "Faisalabad", "Lahore", "Sialkot", "Islamabad"
    };

    for (int i = 0; i < 20; i++)
    {
        string id = "P";

        if (i < 9)
        {
            id += "00";
        }
        else
        {
            id += "0";
        }

        id += to_string(i + 1);

        int customerID = 1001 + (i % 12);

        float weight = 1.5f + (i * 0.5f);

        int priority = priorities[i];

        // Register parcel in ParcelManager
        Parcel* p = parcelManager.registerParcel(
            id,
            customerID,
            sources[i],
            destinations[i],
            weight,
            priority
        );

        if (p != NULL)
        {
            // Insert same parcel into both trees
            bst.insert(p);
            avl.insert(p);

            // Insert parcel into hash table
            hashTable.insert(p);

            // Normal priority goes into Queue
            // Urgent priority goes into Heap
            if (priority <= 2)
            {
                queue.enqueue(id);
            }
            else
            {
                heap.enqueue(id, priority);
            }
        }
    }

    cout << "\n====================================\n";
    cout << "DEMONSTRATION DATA LOADED SUCCESSFULLY\n";
    cout << "====================================\n";

    cout << "Customers: " << customerList.size() << endl;
    cout << "Parcels: " << parcelManager.size() << endl;
    cout << "BST Size: " << bst.size() << endl;
    cout << "AVL Size: " << avl.size() << endl;
    cout << "Hash Table Size: " << hashTable.size() << endl;
    cout << "Urgent Parcels: " << heap.size() << endl;
    cout << "Normal Parcels: " << queue.size() << endl;
    cout << "Graph Locations: " << graph.size() << endl;

    cout << "\nBST Height: " << bst.getHeight() << endl;
    cout << "AVL Height: " << avl.getHeight() << endl;
}
