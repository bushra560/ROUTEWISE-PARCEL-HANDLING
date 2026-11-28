//#include <iostream>
//#include <string>
//#include <limits>
//
//// Your existing headers
//#include "Graph.h"
//#include "HashTable.h"
//#include "ParcelManager.h"
//#include "CustomerList.h"
//#include "BST.h"
//#include "AVL.h"
//#include "Queue.h"
//#include "Heap.h"
//#include "DeliveryHistory.h"
//#include "Stack.h"
//
//using namespace std;
//
//int readInt()
//{
//    int val;
//    while (!(cin >> val))
//    {
//        cin.clear();
//        cin.ignore(numeric_limits<streamsize>::max(), '\n');
//        cout << "Invalid input. Enter a number: ";
//    }
//    cin.ignore(numeric_limits<streamsize>::max(), '\n');
//    return val;
//}
//
//double readDouble()
//{
//    double val;
//    while (!(cin >> val))
//    {
//        cin.clear();
//        cin.ignore(numeric_limits<streamsize>::max(), '\n');
//        cout << "Invalid input. Enter a valid weight: ";
//    }
//    cin.ignore(numeric_limits<streamsize>::max(), '\n');
//    return val;
//}
//
//// Pre-loads cities and roads so Graph options (11-15) work immediately
//void initializeCityNetwork(Graph& cityNetwork)
//{
//    cityNetwork.addLocation("Lahore");
//    cityNetwork.addLocation("Islamabad");
//    cityNetwork.addLocation("Faisalabad");
//    cityNetwork.addLocation("Multan");
//    cityNetwork.addLocation("Peshawar");
//
//    cityNetwork.addRoad("Lahore", "Islamabad", 375);
//    cityNetwork.addRoad("Lahore", "Faisalabad", 180);
//    cityNetwork.addRoad("Faisalabad", "Multan", 240);
//    cityNetwork.addRoad("Lahore", "Multan", 340);
//    cityNetwork.addRoad("Islamabad", "Peshawar", 185);
//}
//
//void displayMenu()
//{
//    cout << "\n==================================================" << endl;
//    cout << "          ROUTEWISE DELIVERY SYSTEM" << endl;
//    cout << "==================================================" << endl;
//    cout << " 1.  Register Customer" << endl;
//    cout << " 2.  Register Parcel" << endl;
//    cout << " 3.  Search Parcel" << endl;
//    cout << " 4.  Add Normal Delivery Request" << endl;
//    cout << " 5.  Add Urgent Delivery Request" << endl;
//    cout << " 6.  Process Next Delivery" << endl;
//    cout << " 7.  Mark Parcel as Delivered" << endl;
//    cout << " 8.  Undo Last Operation" << endl;
//    cout << " 9.  Display Pending Deliveries" << endl;
//    cout << " 10. Display Parcel Records" << endl;
//    cout << " 11. Display City Network" << endl;
//    cout << " 12. BFS Network Traversal" << endl;
//    cout << " 13. DFS Network Traversal" << endl;
//    cout << " 14. Find Shortest Delivery Route" << endl;
//    cout << " 15. Generate Minimum Delivery Network" << endl;
//    cout << " 16. Compare BST and AVL Performance" << endl;
//    cout << " 17. Display System Statistics" << endl;
//    cout << " 18. Exit" << endl;
//    cout << "==================================================" << endl;
//    cout << "Enter your choice: ";
//}
//
//int main()
//{
//    // Instantiate all 10 data structures
//    Graph cityNetwork;
//    HashTable parcelTable(31);      // Prime size for linear probing
//    ParcelManager parcelManager;    // Owns Parcel* objects
//    CustomerList customerList;      // Master customer list
//    BST customerBST;                // Unbalanced BST for customer IDs
//    AVL customerAVL;                // Self-balancing AVL for customer IDs
//    Queue normalQueue;              // FIFO queue for normal deliveries
//    Heap urgentHeap;                // Min-heap / Priority queue for urgent deliveries
//    DeliveryHistory deliveryHistory;// Log of completed deliveries
//    Stack undoStack;                // Stack tracking reversible operations
//
//    cout << "Initializing city road network..." << endl;
//    initializeCityNetwork(cityNetwork);
//
//    int choice = 0;
//    while (choice != 18)
//    {
//        displayMenu();
//        choice = readInt();
//        cout << endl;
//
//        switch (choice)
//        {
//        case 1: // Register Customer (CustomerList + BST + AVL + Stack)
//        {
//            string custID, name, phone, city;
//            cout << "Enter Customer ID: ";
//            getline(cin, custID);
//            cout << "Enter Customer Name: ";
//            getline(cin, name);
//            cout << "Enter Phone: ";
//            getline(cin, phone);
//            cout << "Enter City: ";
//            getline(cin, city);
//
//            // Insert into CustomerList, BST, and AVL <-- match your .h signatures
//            customerList.addCustomer(custID, name, phone, city);
//            customerBST.insert(custID, name);
//            customerAVL.insert(custID, name);
//
//            // Record for Undo
//            undoStack.push("REGISTER_CUSTOMER", custID);
//            cout << "Customer '" << name << "' registered successfully." << endl;
//            break;
//        }
//
//        case 2: // Register Parcel (ParcelManager + HashTable + Graph + Stack)
//        {
//            string trackingID, senderID, originCity, destCity;
//            cout << "Enter Tracking ID: ";
//            getline(cin, trackingID);
//
//            if (parcelTable.search(trackingID) != NULL)
//            {
//                cout << "Error: Parcel with ID '" << trackingID << "' already exists." << endl;
//                break;
//            }
//
//            cout << "Enter Sender Customer ID: ";
//            getline(cin, senderID);
//            cout << "Enter Origin City: ";
//            getline(cin, originCity);
//            cout << "Enter Destination City: ";
//            getline(cin, destCity);
//            cout << "Enter Weight (kg): ";
//            double weight = readDouble();
//
//            // Verify road connectivity in Graph
//            if (!cityNetwork.isReachable(originCity, destCity))
//            {
//                cout << "Warning: No road route exists between "
//                    << originCity << " and " << destCity << "." << endl;
//            }
//
//            // ParcelManager allocates and owns the Parcel* <-- match your .h signature
//            Parcel* newParcel = parcelManager.addParcel(trackingID, senderID, originCity, destCity, weight);
//
//            if (newParcel != NULL && parcelTable.insert(newParcel))
//            {
//                undoStack.push("REGISTER_PARCEL", trackingID);
//                cout << "Parcel '" << trackingID << "' registered and indexed in Hash Table." << endl;
//            }
//            break;
//        }
//
//        case 3: // Search Parcel (HashTable)
//        {
//            string trackingID;
//            cout << "Enter Tracking ID to search: ";
//            getline(cin, trackingID);
//
//            Parcel* found = parcelTable.search(trackingID);
//            if (found != NULL)
//            {
//                cout << "Parcel Found! Tracking ID: " << found->trackingID << endl;
//                // Display remaining fields of your Parcel struct/class:
//                // found->display();
//            }
//            else
//            {
//                cout << "Parcel '" << trackingID << "' not found." << endl;
//            }
//            break;
//        }
//
//        case 4: // Add Normal Delivery Request (HashTable + Queue + Stack)
//        {
//            string trackingID;
//            cout << "Enter Tracking ID for Normal Delivery: ";
//            getline(cin, trackingID);
//
//            Parcel* p = parcelTable.search(trackingID);
//            if (p == NULL)
//            {
//                cout << "Parcel not found. Register the parcel first." << endl;
//            }
//            else
//            {
//                normalQueue.enqueue(p); // <-- match your Queue method
//                undoStack.push("ENQUEUE_NORMAL", trackingID);
//                cout << "Parcel '" << trackingID << "' added to Normal Delivery Queue." << endl;
//            }
//            break;
//        }
//
//        case 5: // Add Urgent Delivery Request (HashTable + Heap + Stack)
//        {
//            string trackingID;
//            cout << "Enter Tracking ID for Urgent Delivery: ";
//            getline(cin, trackingID);
//
//            Parcel* p = parcelTable.search(trackingID);
//            if (p == NULL)
//            {
//                cout << "Parcel not found. Register the parcel first." << endl;
//            }
//            else
//            {
//                cout << "Enter Priority Level (1 = Highest): ";
//                int priority = readInt();
//
//                urgentHeap.insert(p, priority); // <-- match your Heap method
//                undoStack.push("ENQUEUE_URGENT", trackingID);
//                cout << "Parcel '" << trackingID << "' added to Urgent Priority Heap." << endl;
//            }
//            break;
//        }
//
//        case 6: // Process Next Delivery (Heap -> Queue -> Graph)
//        {
//            Parcel* nextParcel = NULL;
//
//            // Urgent Heap always takes priority over Normal Queue
//            if (!urgentHeap.isEmpty())
//            {
//                nextParcel = urgentHeap.extractMin(); // <-- or pop()
//                cout << "Processing URGENT delivery: " << nextParcel->trackingID << endl;
//            }
//            else if (!normalQueue.isEmpty())
//            {
//                nextParcel = normalQueue.dequeue();
//                cout << "Processing NORMAL delivery: " << nextParcel->trackingID << endl;
//            }
//            else
//            {
//                cout << "No pending deliveries in Urgent or Normal queues." << endl;
//                break;
//            }
//
//            // Compute optimal route using Graph
//            // cityNetwork.dijkstra(nextParcel->originCity, nextParcel->destCity);
//            undoStack.push("PROCESS_DELIVERY", nextParcel->trackingID);
//            break;
//        }
//
//        case 7: // Mark Parcel as Delivered (HashTable + DeliveryHistory + Stack)
//        {
//            string trackingID;
//            cout << "Enter Tracking ID to mark as Delivered: ";
//            getline(cin, trackingID);
//
//            Parcel* p = parcelTable.search(trackingID);
//            if (p == NULL)
//            {
//                cout << "Parcel not found." << endl;
//            }
//            else
//            {
//                // p->status = "Delivered";
//                deliveryHistory.addRecord(p); // <-- match your DeliveryHistory method
//                undoStack.push("MARK_DELIVERED", trackingID);
//                cout << "Parcel '" << trackingID << "' marked as Delivered and logged to History." << endl;
//            }
//            break;
//        }
//
//        case 8: // Undo Last Operation (Stack)
//        {
//            if (undoStack.isEmpty())
//            {
//                cout << "Nothing to undo." << endl;
//            }
//            else
//            {
//                // Pop last action from Stack and reverse it <-- match your Stack pop signature
//                // Operation op = undoStack.pop();
//                // Reverse based on op.type (e.g., remove from BST/AVL/CustomerList,
//                // remove from DeliveryHistory, or re-enqueue parcel)
//                cout << "Last operation undone." << endl;
//            }
//            break;
//        }
//
//        case 9: // Display Pending Deliveries (Heap + Queue)
//        {
//            cout << "=== URGENT DELIVERIES (HEAP) ===" << endl;
//            urgentHeap.display();
//            cout << "\n=== NORMAL DELIVERIES (QUEUE) ===" << endl;
//            normalQueue.display();
//            break;
//        }
//
//        case 10: // Display Parcel Records (ParcelManager + HashTable + DeliveryHistory)
//        {
//            cout << "=== ALL REGISTERED PARCELS ===" << endl;
//            parcelManager.displayAll();
//            cout << "\n=== HASH TABLE SLOTS ===" << endl;
//            parcelTable.display();
//            cout << "\n=== COMPLETED DELIVERY HISTORY ===" << endl;
//            deliveryHistory.display();
//            break;
//        }
//
//        case 11: // Display City Network (Graph)
//        {
//            cityNetwork.displayAdjacencyList();
//            cout << endl;
//            cityNetwork.displayAdjacencyMatrix();
//            break;
//        }
//
//        case 12: // BFS Network Traversal (Graph)
//        {
//            string startCity;
//            cout << "Enter starting city for BFS: ";
//            getline(cin, startCity);
//            cityNetwork.BFS(startCity);
//            break;
//        }
//
//        case 13: // DFS Network Traversal (Graph)
//        {
//            string startCity;
//            cout << "Enter starting city for DFS: ";
//            getline(cin, startCity);
//            cityNetwork.DFS(startCity);
//            break;
//        }
//
//        case 14: // Find Shortest Delivery Route (Graph)
//        {
//            string src, dest;
//            cout << "Enter Source City: ";
//            getline(cin, src);
//            cout << "Enter Destination City: ";
//            getline(cin, dest);
//            cityNetwork.dijkstra(src, dest);
//            break;
//        }
//
//        case 15: // Generate Minimum Delivery Network (Graph)
//        {
//            cityNetwork.primMST();
//            break;
//        }
//
//        case 16: // Compare BST and AVL Performance (BST + AVL)
//        {
//            cout << "=== BST vs AVL PERFORMANCE ===" << endl;
//            cout << "BST Height : " << customerBST.getHeight() << endl;
//            cout << "AVL Height : " << customerAVL.getHeight() << endl;
//            // If your trees track comparison counts:
//            // cout << "BST Comparisons : " << customerBST.getComparisons() << endl;
//            // cout << "AVL Comparisons : " << customerAVL.getComparisons() << endl;
//            break;
//        }
//
//        case 17: // Display System Statistics (All Structures)
//        {
//            cout << "=== SYSTEM STATISTICS ===" << endl;
//            cout << "Registered Customers    : " << customerList.size() << endl;
//            cout << "BST Height / AVL Height : " << customerBST.getHeight()
//                << " / " << customerAVL.getHeight() << endl;
//            cout << "Registered Parcels      : " << parcelTable.size() << endl;
//            cout << "Hash Table Collisions   : " << parcelTable.getCollisions() << endl;
//            cout << "Urgent Queue (Heap)     : " << urgentHeap.size() << endl;
//            cout << "Normal Queue (FIFO)     : " << normalQueue.size() << endl;
//            cout << "Completed Deliveries    : " << deliveryHistory.size() << endl;
//            cout << "Cities in Graph         : " << cityNetwork.size() << endl;
//            cout << "Undo Stack Depth        : " << undoStack.size() << endl;
//            break;
//        }
//
//        case 18: // Exit
//        {
//            cout << "Exiting Routewise Delivery System. Goodbye!" << endl;
//            break;
//        }
//
//        default:
//        {
//            cout << "Invalid choice. Please enter a number between 1 and 18." << endl;
//            break;
//        }
//        }
//    }
//
//    return 0;
//}
#include "Graph.h"
#include <iostream>
#include <string>
using namespace std;

int main()
{
    Graph cityNetwork;
    int choice;

    // Sample city locations
    cityNetwork.addLocation("A");
    cityNetwork.addLocation("B");
    cityNetwork.addLocation("C");
    cityNetwork.addLocation("D");
    cityNetwork.addLocation("E");

    // Sample undirected roads and distances (km)
    cityNetwork.addRoad("A", "B", 10);
    cityNetwork.addRoad("A", "C", 20);
    cityNetwork.addRoad("B", "C", 5);
    cityNetwork.addRoad("B", "D", 15);
    cityNetwork.addRoad("C", "D", 10);
    cityNetwork.addRoad("C", "E", 25);
    cityNetwork.addRoad("D", "E", 8);

    do
    {
        cout << "\n========== CITY DELIVERY NETWORK ==========" << endl;
        cout << "1. Add location" << endl;
        cout << "2. Add road" << endl;
        cout << "3. Display adjacency list" << endl;
        cout << "4. Display adjacency matrix" << endl;
        cout << "5. BFS traversal" << endl;
        cout << "6. DFS traversal" << endl;
        cout << "7. Check reachability" << endl;
        cout << "8. Find shortest route (Dijkstra)" << endl;
        cout << "9. Find minimum network cost (Prim MST)" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            string name;
            cout << "Enter location name: ";
            cin >> name;
            cityNetwork.addLocation(name);
        }
        else if (choice == 2)
        {
            string src, dest;
            int distance;
            cout << "Enter source location: ";
            cin >> src;
            cout << "Enter destination location: ";
            cin >> dest;
            cout << "Enter road distance in km: ";
            cin >> distance;
            cityNetwork.addRoad(src, dest, distance);
        }
        else if (choice == 3)
        {
            cityNetwork.displayAdjacencyList();
        }
        else if (choice == 4)
        {
            cityNetwork.displayAdjacencyMatrix();
        }
        else if (choice == 5)
        {
            string start;
            cout << "Enter starting location: ";
            cin >> start;
            cityNetwork.BFS(start);
        }
        else if (choice == 6)
        {
            string start;
            cout << "Enter starting location: ";
            cin >> start;
            cityNetwork.DFS(start);
        }
        else if (choice == 7)
        {
            string src, dest;
            cout << "Enter source location: ";
            cin >> src;
            cout << "Enter destination location: ";
            cin >> dest;

            if (cityNetwork.isReachable(src, dest))
                cout << "A route exists between these locations." << endl;
            else
                cout << "No route exists, or one of the locations is invalid." << endl;
        }
        else if (choice == 8)
        {
            string src, dest;
            cout << "Enter source location: ";
            cin >> src;
            cout << "Enter destination location: ";
            cin >> dest;
            cityNetwork.dijkstra(src, dest);
        }
        else if (choice == 9)
        {
            cityNetwork.primMST();
        }
        else if (choice == 0)
        {
            cout << "Exiting city network..." << endl;
        }
        else
        {
            cout << "Invalid choice. Try again." << endl;
        }

    } while (choice != 0);

    return 0;
}
