
# RouteWise – Smart Delivery and Route System

RouteWise is a C++ courier management system developed for the CL2001 Data Structures Lab project. It manages customers, parcels, delivery requests, tracking, and city routes using different data structures and algorithms.
## Project Overview

RouteWise is designed to make courier and delivery management easier by organizing customers, parcels, delivery requests, and city routes in one system.

The system manages normal and urgent deliveries separately. Normal parcels are processed in FIFO order, while urgent parcels are handled according to their priority. It also provides parcel tracking, delivery history, and undo operations.

RouteWise uses various data structures and algorithms to manage records efficiently and find routes between cities. It demonstrates the practical application of data structures such as linked lists, queues, heaps, trees, hash tables, stacks, and graphs. 
## Features
- Customer and parcel management
- Parcel tracking using a hash table
- Normal delivery using a FIFO queue
- Urgent delivery using a max heap
- Delivery history and undo operations
- City network using a graph
- BFS, DFS, Dijkstra's shortest path, and Prim's MST
- BST and AVL tree operations

## Time Complexity

| Data Structure / Operation | Time Complexity |
|----------------------------|-----------------|
| Customer Search (Linked List) | O(n) |
| Parcel Registration | O(n) |
| BST Search / Insert (Average) | O(log n) |
| BST Search / Insert (Worst) | O(n) |
| AVL Search / Insert | O(log n) |
| Hash Table Search (Average) | O(1) |
| Hash Table Search (Worst) | O(n) |
| Max Heap Insert / Remove | O(log n) |
| Queue Insert / Remove | O(1) |
| Stack Push / Pop | O(1) |
| Delivery History Insert | O(1) |
| Delivery History Search / Remove | O(n) |
| BFS | O(V + E) |
| DFS (Adjacency Matrix) | O(V²) |
| Reachability (BFS) | O(V + E) |
| Dijkstra's Algorithm | O(V² + E) |
| Prim's MST | O(V² + E) |

**Note:** `n` represents the number of elements, `V` represents the number of vertices, and `E` represents the number of edges. Actual performance may vary depending on the data and implementation.

## Data Structures
Linked List, BST, AVL Tree, Hash Table, Queue, Max Heap, Stack, Doubly Linked List, and Graph.


## Project Members
- Umaima Abdual Aziz
- Midhat Batool
- Bushra Ejaz

