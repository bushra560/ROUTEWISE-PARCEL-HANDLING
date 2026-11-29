
#include "header.h"

int main()
{
    ParcelManager parcelManager;
    CustomerList customerList;
    BST bst;
    AVL avl;
    HashTable hashTable(101);
    Heap heap;
    Queue queue;
    Stack stack;
    DeliveryHistory deliveryHistory;
    Graph graph;

    // Load demonstration dataset
    loadDemoData(
        customerList,
        parcelManager,
        bst,
        avl,
        hashTable,
        heap,
        queue,
        stack,
        deliveryHistory,
        graph
    );

    int choice;

    do
    {
        cout << "\n========== ROUTEWISE DELIVERY SYSTEM ==========\n";
        cout << "1. Register Customer\n";
        cout << "2. Register Parcel\n";
        cout << "3. Search Parcel\n";
        cout << "4. Add Normal Delivery Request\n";
        cout << "5. Add Urgent Delivery Request\n";
        cout << "6. Process Next Delivery\n";
        cout << "7. Mark Parcel as Delivered\n";
        cout << "8. Undo Last Operation\n";
        cout << "9. Display Pending Deliveries\n";
        cout << "10. Display Parcel Records\n";
        cout << "11. Display City Network\n";
        cout << "12. BFS Network Traversal\n";
        cout << "13. DFS Network Traversal\n";
        cout << "14. Find Shortest Delivery Route\n";
        cout << "15. Generate Minimum Delivery Network\n";
        cout << "16. Compare BST and AVL Performance\n";
        cout << "17. Display System Statistics\n";
        cout << "18. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {

            // =====================================
            // 1. REGISTER CUSTOMER
            // =====================================

        case 1:
        {
            Customer c;

            cout << "\nEnter Customer ID: ";
            cin >> c.customerID;

            cout << "Enter Customer Name: ";
            cin >> c.name;

            cout << "Enter Phone Number: ";
            cin >> c.phone;

            cout << "Enter Address: ";
            cin >> c.address;

            if (customerList.insert(c))
            {
                cout << "Customer registered successfully.\n";
            }
            else
            {
                cout << "Customer registration failed.\n";
            }

            break;
        }

        // =====================================
        // 2. REGISTER PARCEL
        // =====================================

        case 2:
        {
            string id, source, destination;
            int customerID, priority;
            float weight;

            cout << "\nEnter Tracking ID: ";
            cin >> id;

            cout << "Enter Customer ID: ";
            cin >> customerID;

            // Check whether customer exists
            if (customerList.search(customerID) == NULL)
            {
                cout << "Customer does not exist. Register customer first.\n";
                break;
            }

            cout << "Enter Source: ";
            cin >> source;

            cout << "Enter Destination: ";
            cin >> destination;

            cout << "Enter Weight: ";
            cin >> weight;

            cout << "Enter Priority (1-5): ";
            cin >> priority;

            if (priority < 1 || priority > 5 || weight <= 0)
            {
                cout << "Invalid weight or priority.\n";
                break;
            }

            Parcel* p = parcelManager.registerParcel(
                id, customerID, source, destination, weight, priority
            );

            if (p != NULL)
            {
                // Insert parcel into searching structures
                bst.insert(p);
                avl.insert(p);
                hashTable.insert(p);

                cout << "Parcel record added successfully.\n";
                cout << "Now add a normal or urgent delivery request.\n";
            }

            break;
        }

        // =====================================
        // 3. SEARCH PARCEL
        // =====================================

        case 3:
        {
            string id;

            cout << "\nEnter Tracking ID: ";
            cin >> id;

            // Search through Hash Table
            Parcel* p = hashTable.search(id);

            if (p != NULL)
            {
                cout << "\nParcel found!\n";
                cout << "Tracking ID: " << p->trackingID << endl;
                cout << "Customer ID: " << p->customerID << endl;
                cout << "Source: " << p->source << endl;
                cout << "Destination: " << p->destination << endl;
                cout << "Weight: " << p->weight << " kg" << endl;
                cout << "Priority: " << p->priority << endl;
                cout << "Status: " << p->status << endl;
            }
            else
            {
                cout << "Parcel not found.\n";
            }

            break;
        }

        // =====================================
        // 4. ADD NORMAL DELIVERY REQUEST
        // =====================================

        case 4:
        {
            string id;

            cout << "\nEnter Tracking ID: ";
            cin >> id;

            Parcel* p = parcelManager.searchParcel(id);

            if (p == NULL)
            {
                cout << "Parcel not found.\n";
            }
            else if (p->status != "Pending")
            {
                cout << "Parcel is not available for a new request.\n";
            }
            else if (p->priority > 2)
            {
                cout << "This parcel has urgent priority.\n";
                cout << "Use option 5 instead.\n";
            }
            else
            {
                queue.enqueue(id);
                p->status = "Queued Normal";

                cout << "Normal delivery request added successfully.\n";
            }

            break;
        }

        // =====================================
        // 5. ADD URGENT DELIVERY REQUEST
        // =====================================

        case 5:
        {
            string id;

            cout << "\nEnter Tracking ID: ";
            cin >> id;

            Parcel* p = parcelManager.searchParcel(id);

            if (p == NULL)
            {
                cout << "Parcel not found.\n";
            }
            else if (p->status != "Pending")
            {
                cout << "Parcel is not available for a new request.\n";
            }
            else if (p->priority <= 2)
            {
                cout << "This parcel has normal priority.\n";
                cout << "Use option 4 instead.\n";
            }
            else
            {
                heap.enqueue(id, p->priority);
                p->status = "Queued Urgent";

                cout << "Urgent delivery request added successfully.\n";
            }

            break;
        }

        // =====================================
        // 6. PROCESS NEXT DELIVERY
        // =====================================

        case 6:
        {
            string id;
            int priority;
            bool processed = false;
            string requestType;
            string oldStatus;

            // Urgent parcels are processed first
            if (heap.dequeue(id, priority))
            {
                processed = true;
                requestType = "Urgent";
                oldStatus = "Queued Urgent";
            }
            // If urgent heap is empty, process normal parcel
            else if (queue.dequeue(id))
            {
                processed = true;
                priority = 1;
                requestType = "Normal";
                oldStatus = "Queued Normal";
            }

            if (processed)
            {
                Parcel* p = parcelManager.searchParcel(id);

                if (p != NULL)
                {
                    // Store operation for undo
                    stack.push(
                        id,
                        oldStatus,
                        "In Transit",
                        requestType,
                        priority
                    );

                    p->status = "In Transit";

                    cout << "\nDelivery processing started!\n";
                    cout << "Tracking ID: " << id << endl;
                    cout << "Request Type: " << requestType << endl;
                    cout << "Status: In Transit\n";
                }
            }
            else
            {
                cout << "No pending deliveries available.\n";
            }

            break;
        }

        // =====================================
        // 7. MARK PARCEL AS DELIVERED
        // =====================================

        case 7:
        {
            string id;

            cout << "\nEnter Tracking ID: ";
            cin >> id;

            Parcel* p = parcelManager.searchParcel(id);

            if (p == NULL)
            {
                cout << "Parcel not found.\n";
            }
            else if (p->status != "In Transit")
            {
                cout << "Only parcels currently in transit can be delivered.\n";
            }
            else
            {
                // Save previous status for undo
                stack.push(
                    id,
                    p->status,
                    "Delivered",
                    p->priority > 2 ? "Urgent" : "Normal",
                    p->priority
                );

                p->status = "Delivered";

                deliveryHistory.addDelivery(id);

                cout << "Parcel marked as delivered successfully.\n";
            }

            break;
        }

        // =====================================
        // 8. UNDO LAST OPERATION
        // =====================================

        case 8:
        {
            Stack::Operation operation;

            if (stack.pop(operation))
            {
                Parcel* p = parcelManager.searchParcel(
                    operation.trackingID
                );

                if (p != NULL)
                {
                    // Restore previous status
                    p->status = operation.oldStatus;

                    // If undoing delivery, remove from history
                    if (operation.newStatus == "Delivered")
                    {
                        deliveryHistory.removeDelivery(
                            operation.trackingID
                        );

                        cout << "Delivery status has been undone.\n";
                    }
                    // If undoing processing, return parcel to its queue
                    else if (operation.oldStatus == "Queued Normal")
                    {
                        queue.enqueue(operation.trackingID);

                        cout << "Parcel returned to normal queue.\n";
                    }
                    else if (operation.oldStatus == "Queued Urgent")
                    {
                        heap.enqueue(
                            operation.trackingID,
                            operation.priority
                        );

                        cout << "Parcel returned to urgent queue.\n";
                    }

                    cout << "Parcel: " << operation.trackingID << endl;
                    cout << "Restored Status: " << p->status << endl;
                }
            }
            else
            {
                cout << "No operation available to undo.\n";
            }

            break;
        }

        // =====================================
        // 9. DISPLAY PENDING DELIVERIES
        // =====================================

        case 9:
        {
            cout << "\n========== URGENT DELIVERIES ==========\n";
            heap.display();

            cout << "\n========== NORMAL DELIVERIES ==========\n";
            queue.display();

            break;
        }

        // =====================================
        // 10. DISPLAY PARCEL RECORDS
        // =====================================

        case 10:
        {
            cout << "\n========== PARCEL RECORDS ==========\n";
            parcelManager.displayParcels();

            break;
        }

        // =====================================
        // 11. DISPLAY CITY NETWORK
        // =====================================

        case 11:
        {
            cout << "\n========== CITY NETWORK ==========\n";

            cout << "\n--- ADJACENCY LIST ---\n";
            graph.displayAdjacencyList();

            cout << "\n--- ADJACENCY MATRIX ---\n";
            graph.displayAdjacencyMatrix();

            break;
        }

        // =====================================
        // 12. BFS NETWORK TRAVERSAL
        // =====================================

        case 12:
        {
            string start;

            cout << "\nEnter Starting City: ";
            cin >> start;

            graph.BFS(start);

            break;
        }

        // =====================================
        // 13. DFS NETWORK TRAVERSAL
        // =====================================

        case 13:
        {
            string start;

            cout << "\nEnter Starting City: ";
            cin >> start;

            graph.DFS(start);

            break;
        }

        // =====================================
        // 14. FIND SHORTEST DELIVERY ROUTE
        // =====================================

        case 14:
        {
            string source, destination;

            cout << "\nEnter Source City: ";
            cin >> source;

            cout << "Enter Destination City: ";
            cin >> destination;

            graph.dijkstra(source, destination);

            break;
        }

        // =====================================
        // 15. GENERATE MINIMUM DELIVERY NETWORK
        // =====================================

        case 15:
        {
            graph.primMST();

            break;
        }

        // =====================================
        // 16. COMPARE BST AND AVL PERFORMANCE
        // =====================================

        case 16:
        {
            cout << "\n========== BST AND AVL COMPARISON ==========\n";

            cout << "\nBST:\n";
            cout << "Number of Parcels: " << bst.size() << endl;
            cout << "Tree Height: " << bst.getHeight() << endl;

            cout << "\nAVL:\n";
            cout << "Number of Parcels: " << avl.size() << endl;
            cout << "Tree Height: " << avl.getHeight() << endl;

            cout << "\n--- BST PARCEL RECORDS ---\n";
            bst.inorder();

            cout << "\n--- AVL PARCEL RECORDS ---\n";
            avl.inorder();

            break;
        }

        // =====================================
        // 17. DISPLAY SYSTEM STATISTICS
        // =====================================

        case 17:
        {
            cout << "\n========== SYSTEM STATISTICS ==========\n";

            cout << "Total Customers: "
                << customerList.size() << endl;

            cout << "Total Parcels: "
                << parcelManager.size() << endl;

            cout << "Hash Table Records: "
                << hashTable.size() << endl;

            cout << "Hash Collisions: "
                << hashTable.getCollisions() << endl;

            cout << "BST Records: "
                << bst.size() << endl;

            cout << "AVL Records: "
                << avl.size() << endl;

            cout << "Urgent Pending Deliveries: "
                << heap.size() << endl;

            cout << "Normal Pending Deliveries: "
                << queue.size() << endl;

            cout << "Undo Operations Available: "
                << stack.size() << endl;

            cout << "Completed Deliveries: "
                << deliveryHistory.size() << endl;

            cout << "City Network Locations: "
                << graph.size() << endl;

            break;
        }

        // =====================================
        // 18. EXIT
        // =====================================

        case 18:
        {
            cout << "\nExiting RouteWise Delivery System.\n";
            break;
        }

        default:
        {
            cout << "Invalid choice. Please try again.\n";
            break;
        }

        }

    } while (choice != 18);

    return 0;
}
