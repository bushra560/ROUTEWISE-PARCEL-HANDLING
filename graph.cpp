#include "Graph.h"
#include <iostream>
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