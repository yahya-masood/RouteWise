#include <iostream>
#include <string>
#include "Records/RecordsModule.h"
#include "Dispatch/DispatchModule.h"
#include "Network/NetworkModule.h"
#include "Index/IndexModule.h"

using namespace std;

int readInt(string message) {
    int value;
    cout << message;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid number. Try again: ";
    }
    cin.ignore(1000, '\n');
    return value;
}

double readDouble(string message) {
    double value;
    cout << message;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid number. Try again: ";
    }
    cin.ignore(1000, '\n');
    return value;
}

string readText(string message) {
    string text;
    cout << message;
    getline(cin, text);
    return text;
}

void showMenu() {
    cout << endl;
    cout << "========== ROUTEWISE MENU ==========" << endl;
    cout << " RECORDS" << endl;
    cout << "  1. Add customer" << endl;
    cout << "  2. Add parcel" << endl;
    cout << "  3. Display customers" << endl;
    cout << "  4. Display parcels" << endl;
    cout << " DISPATCH" << endl;
    cout << "  5. Process next delivery" << endl;
    cout << "  6. Mark parcel as delivered" << endl;
    cout << "  7. Undo last operation" << endl;
    cout << "  8. Display pending deliveries" << endl;
    cout << "  9. Display delivery history" << endl;
    cout << " NETWORK" << endl;
    cout << " 10. Add location" << endl;
    cout << " 11. Add road" << endl;
    cout << " 12. Display network" << endl;
    cout << " 13. BFS traversal" << endl;
    cout << " 14. DFS traversal" << endl;
    cout << " 15. Check reachability" << endl;
    cout << " 16. Shortest path" << endl;
    cout << " 17. Minimum spanning tree" << endl;
    cout << " INDEX" << endl;
    cout << " 18. Search parcel (BST and AVL)" << endl;
    cout << " 19. Display BST" << endl;
    cout << " 20. Display AVL" << endl;
    cout << " 21. Compare trees" << endl;
    cout << " SYSTEM" << endl;
    cout << " 22. System statistics" << endl;
    cout << "  0. Exit" << endl;
}

int main() {
    RecordsModule records;
    DispatchModule dispatch;
    NetworkModule network;
    IndexModule index;

    int nextArrivalOrder = 1;
    int choice = -1;

    while (choice != 0) {
        showMenu();
        choice = readInt("Enter your choice: ");
        cout << endl;

        if (choice == 1) {
            Customer customer;
            customer.customerId = readInt("Customer ID: ");
            customer.name = readText("Name: ");
            customer.phone = readText("Phone: ");
            customer.address = readText("Address: ");

            if (records.addCustomer(customer)) {
                cout << "Customer added." << endl;
            } else {
                cout << "Customer ID already exists." << endl;
            }
        }
        else if (choice == 2) {
            Parcel parcel;
            parcel.trackingId = readInt("Tracking ID: ");
            parcel.customerId = readInt("Customer ID: ");

            if (records.findCustomer(parcel.customerId) == NULL) {
                cout << "Customer not found. Add the customer first." << endl;
            } else {
                parcel.source = readText("Source: ");
                parcel.destination = readText("Destination: ");
                parcel.weight = readDouble("Weight: ");
                parcel.priority = readInt("Priority (higher number = more urgent): ");
                parcel.status = Registered;
                parcel.arrivalOrder = nextArrivalOrder;

                Parcel* saved = records.addParcel(parcel);

                if (saved == NULL) {
                    cout << "Tracking ID already exists." << endl;
                } else {
                    nextArrivalOrder++;
                    index.insert(saved);

                    int type = readInt("Delivery type (1 = Normal, 2 = Urgent): ");
                    bool queued = false;
                    if (type == 2) {
                        queued = dispatch.addUrgentRequest(saved);
                    } else {
                        queued = dispatch.addNormalRequest(saved);
                    }

                    cout << "Parcel registered." << endl;
                    if (queued) {
                        cout << "Parcel added to the delivery list." << endl;
                    } else {
                        cout << "Parcel could not be added to the delivery list." << endl;
                    }
                }
            }
        }
        else if (choice == 3) {
            records.displayCustomers();
        }
        else if (choice == 4) {
            records.displayParcels();
        }
        else if (choice == 5) {
            dispatch.processNextDelivery();
        }
        else if (choice == 6) {
            int id = readInt("Tracking ID of the parcel: ");
            Parcel* parcel = records.findParcel(id);
            if (parcel == NULL) {
                cout << "Parcel not found." << endl;
            } else if (!dispatch.markDelivered(parcel)) {
                cout << "Parcel must be in transit before it can be delivered." << endl;
            }
        }
        else if (choice == 7) {
            dispatch.undoLastOperation();
        }
        else if (choice == 8) {
            dispatch.displayPending();
        }
        else if (choice == 9) {
            dispatch.displayHistory();
        }
        else if (choice == 10) {
            string name = readText("Location name: ");
            if (network.addLocation(name)) {
                cout << "Location added." << endl;
            } else {
                cout << "Location could not be added." << endl;
            }
        }
        else if (choice == 11) {
            string from = readText("From location: ");
            string to = readText("To location: ");
            double distance = readDouble("Distance: ");
            if (network.addRoad(from, to, distance)) {
                cout << "Road added." << endl;
            } else {
                cout << "Road could not be added. Check the location names." << endl;
            }
        }
        else if (choice == 12) {
            network.displayNetwork();
        }
        else if (choice == 13) {
            string start = readText("Start location: ");
            network.bfs(start);
        }
        else if (choice == 14) {
            string start = readText("Start location: ");
            network.dfs(start);
        }
        else if (choice == 15) {
            string from = readText("From location: ");
            string to = readText("To location: ");
            if (network.isReachable(from, to)) {
                cout << to << " is reachable from " << from << "." << endl;
            } else {
                cout << to << " is not reachable from " << from << "." << endl;
            }
        }
        else if (choice == 16) {
            string from = readText("From location: ");
            string to = readText("To location: ");
            network.shortestPath(from, to);
        }
        else if (choice == 17) {
            network.minimumSpanningTree();
        }
        else if (choice == 18) {
            int id = readInt("Tracking ID to search: ");
            Parcel* inBst = index.searchBST(id);
            Parcel* inAvl = index.searchAVL(id);

            if (inBst == NULL || inAvl == NULL) {
                cout << "Parcel not found." << endl;
            } else {
                cout << "Found in BST and AVL." << endl;
                cout << "Tracking ID: " << inAvl->trackingId << endl;
                cout << "Customer ID: " << inAvl->customerId << endl;
                cout << "From: " << inAvl->source << " To: " << inAvl->destination << endl;
                cout << "Weight: " << inAvl->weight << endl;
                cout << "Priority: " << inAvl->priority << endl;
            }
        }
        else if (choice == 19) {
            index.displayBST();
        }
        else if (choice == 20) {
            index.displayAVL();
        }
        else if (choice == 21) {
            index.compareTrees();
        }
        else if (choice == 22) {
            cout << "========== SYSTEM STATISTICS ==========" << endl;
            cout << "Customers: " << records.customerCount() << endl;
            cout << "Parcels: " << records.parcelCount() << endl;
            cout << "Pending deliveries: " << dispatch.pendingCount() << endl;
            cout << "BST height: " << index.bstHeight() << endl;
            cout << "AVL height: " << index.avlHeight() << endl;
        }
        else if (choice == 0) {
            cout << "Goodbye." << endl;
        }
        else {
            cout << "Invalid choice. Try again." << endl;
        }
    }

    return 0;
}