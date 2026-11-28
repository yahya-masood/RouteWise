# 🚚 RouteWise — Smart Delivery and Route Optimization System

> A console-based C++ courier management system built entirely on **hand-written data structures** — linked lists, stack, queue, heap, hash table, BST, AVL tree and graph — with no STL containers.

**Course:** CL2001 — Data Structures Lab
**University:** National University of Computer and Emerging Sciences (FAST-NUCES)
**Language:** C++ (C++11)  |  **Platform:** Console application  |  **Repository:** [yahya-masood/RouteWise](https://github.com/yahya-masood/RouteWise)

---

## 📑 Table of Contents

1. [Project Overview](#-project-overview)
2. [Team Members and Work Distribution](#-team-members-and-work-distribution)
3. [Key Features](#-key-features)
4. [Data Structures and Where They Are Used](#-data-structures-and-where-they-are-used)
5. [Project Structure](#-project-structure)
6. [Shared Data Models](#-shared-data-models)
7. [Module Interfaces](#-module-interfaces)
8. [Memory Management and Ownership](#-memory-management-and-ownership)
9. [Build and Run Instructions](#-build-and-run-instructions)
10. [Main Menu](#-main-menu)
11. [Sample Dataset](#-sample-dataset)
12. [Time Complexity](#-time-complexity)
13. [Screenshots](#-screenshots)
14. [Coding Standards](#-coding-standards)
15. [Git Workflow](#-git-workflow)
16. [Optional Enhancements](#-optional-enhancements)
17. [Acknowledgements](#-acknowledgements)

---

## 📖 Project Overview

RouteWise is a console-based delivery and route-optimization system for a courier company operating across multiple locations in a city. A growing courier company receives both routine and urgent parcels throughout the day. Manual handling makes it hard to:

- prioritize urgent parcels,
- track completed deliveries,
- find parcel records quickly,
- check whether a destination is reachable, and
- choose efficient routes.

RouteWise solves these problems in one integrated application. Each data structure is used to solve a real problem in the system rather than being shown in isolation.

### Project Objectives

- Apply pointers and dynamic memory management in a substantial C++ application.
- Build and integrate custom linear structures: linked lists, stack and queue.
- Implement searchable and priority-based structures: BST, AVL tree, heap and hash table.
- Represent a road network as a graph and implement traversal and optimization algorithms.
- Demonstrate professional organization, testing, documentation and team collaboration.

---

## 👥 Team Members and Work Distribution

| # | Member | Module | Folder | Responsibilities |
|---|--------|--------|--------|------------------|
| 1 | **Yahya** | Records Module | `src/Records/` | Customer and parcel management, custom linked list, custom hash table with probing, search and display of records |
| 2 | **Awaiz** | Dispatch Module | `src/Dispatch/` | Normal-delivery queue, urgent-delivery heap, undo stack, delivery-history linked list, delivery processing |
| 3 | **Sami** | Network Module | `src/Network/` | City graph (adjacency list + matrix), BFS, DFS, reachability, shortest path, minimum spanning tree |
| 4 | **Ibtasam** | Index Module + Integration | `src/Index/`, `src/main.cpp` | BST, AVL tree, tree-height comparison, integration of all modules, final console menu, system statistics |

### Detailed Responsibilities

#### 🔹 Yahya — Records Module (`RecordsModule`)
- Add and find customers; register and find parcels.
- Custom singly linked list (`CustomerList`) for customer storage.
- Custom hash table (`HashTable`) with collision handling by probing, for fast parcel lookup by tracking ID.
- Display all customer and parcel records.
- **Owns** all dynamically allocated `Customer` and `Parcel` objects and releases them in its destructor.

#### 🔹 Awaiz — Dispatch Module (`DispatchModule`)
- `Queue` — normal deliveries in FIFO order.
- `Heap` — urgent deliveries: higher priority first; equal priority resolved by earlier arrival.
- `Stack` — undo of the most recent status-changing operation.
- `HistoryList` — linked list of processed and delivered parcels.
- Process the next delivery, mark parcels as delivered, undo, and display pending deliveries and history.

#### 🔹 Sami — Network Module (`NetworkModule`)
- `Graph` — locations as vertices, roads as weighted edges, stored as both adjacency list and adjacency matrix.
- BFS (using a custom/array-based queue) and DFS traversal.
- Reachability check between two locations.
- Shortest path using Dijkstra's algorithm.
- Minimum spanning tree using Prim's algorithm.

#### 🔹 Ibtasam — Index Module and Integration (`IndexModule`, `main.cpp`)
- Binary Search Tree and AVL Tree indexed by tracking ID.
- Insert, search, display, and height calculation for both trees.
- BST vs AVL comparison.
- Single `main()` that connects all four modules through the final menu, plus system statistics.

---

## ✨ Key Features

- **Customer and parcel registration** with dynamically allocated records.
- **Fast parcel tracking** through a custom hash table with probing.
- **Normal delivery requests** served in strict arrival order (FIFO queue).
- **Urgent delivery requests** served by priority using a heap, with arrival order as the tie-breaker.
- **Mark as delivered** and **undo last operation** (stack-based), keeping parcel status and history consistent.
- **Delivery history** maintained as a linked list.
- **Ordered parcel index** using both a BST and an AVL tree, with a height comparison.
- **City road network** with add-location, add-road and display (adjacency list and matrix).
- **BFS and DFS** network traversal and **reachability checking**.
- **Shortest delivery route** with total distance.
- **Minimum spanning tree** showing selected roads and total network cost.
- **System statistics** across all modules.

---

## 🧱 Data Structures and Where They Are Used

| Data Structure / Algorithm | Implemented In | Purpose in RouteWise |
|---|---|---|
| Pointers & dynamic memory | All modules | Customer, parcel, node, tree and graph records |
| Singly linked list | `Records/CustomerList` | Customer storage |
| Linked list | `Dispatch/HistoryList` | Delivery history |
| Hash table with probing | `Records/HashTable` | Parcel lookup by tracking ID |
| Queue (FIFO) | `Dispatch/Queue` | Normal delivery requests |
| Binary heap (priority queue) | `Dispatch/Heap` | Urgent delivery scheduling |
| Stack (LIFO) | `Dispatch/Stack` | Undo last operation |
| Binary Search Tree | `Index/BST` | Ordered parcel index |
| AVL Tree | `Index/AVL` | Balanced parcel index |
| Graph (adjacency list + matrix) | `Network/Graph` | City road network |
| BFS (with queue) | `Network/Graph` | Level-order network traversal |
| DFS | `Network/Graph` | Depth-first traversal |
| Dijkstra's algorithm | `Network/Graph` | Shortest delivery route |
| Prim's algorithm | `Network/Graph` | Minimum-cost network |

> ⚠️ **No STL containers** (`vector`, `list`, `stack`, `queue`, `deque`, `map`, `unordered_map`, `set`, `priority_queue`) are used. Only `iostream`, `string` and `fstream` are allowed.

---

## 📁 Project Structure

```text
RouteWise/
│
├── src/
│   ├── Models.h                  # Shared Customer, Parcel, ParcelStatus
│   │
│   ├── Records/                  # Yahya
│   │   ├── CustomerList.h / .cpp
│   │   ├── HashTable.h / .cpp
│   │   └── RecordsModule.h / .cpp
│   │
│   ├── Dispatch/                 # Awaiz
│   │   ├── Queue.h / .cpp
│   │   ├── Heap.h / .cpp
│   │   ├── Stack.h / .cpp
│   │   ├── HistoryList.h / .cpp
│   │   └── DispatchModule.h / .cpp
│   │
│   ├── Network/                  # Sami
│   │   ├── Graph.h / .cpp
│   │   └── NetworkModule.h / .cpp
│   │
│   ├── Index/                    # Ibtasam
│   │   ├── BST.h / .cpp
│   │   ├── AVL.h / .cpp
│   │   └── IndexModule.h / .cpp
│   │
│   └── main.cpp                  # Ibtasam — the only main()
│
├── data/                         # Sample datasets
├── screenshots/                  # Output screenshots
└── README.md
```

---

## 📦 Shared Data Models

All modules share one file, `src/Models.h`, and include it with `#include "../Models.h"`.

```cpp
enum ParcelStatus { Registered, Pending, InTransit, Delivered };

struct Customer {
    int customerId;
    string name;
    string phone;
    string address;
};

struct Parcel {
    int trackingId;
    int customerId;
    string source;
    string destination;
    double weight;
    int priority;
    ParcelStatus status;
    int arrivalOrder;
};
```

Only one `Customer`, one `Parcel` and one `ParcelStatus` exist in the whole project, and no module may change them independently.

---

## 🔌 Module Interfaces

### RecordsModule
```cpp
bool      addCustomer(const Customer& customer);
Parcel*   addParcel(const Parcel& parcel);
Customer* findCustomer(int customerId);
Parcel*   findParcel(int trackingId);
void      displayCustomers() const;
void      displayParcels() const;
int       customerCount() const;
int       parcelCount() const;
```

### DispatchModule
```cpp
bool    addNormalRequest(Parcel* parcel);
bool    addUrgentRequest(Parcel* parcel);
Parcel* processNextDelivery();
bool    markDelivered(Parcel* parcel);
bool    undoLastOperation();
void    displayPending() const;
void    displayHistory() const;
int     pendingCount() const;
```

### NetworkModule
```cpp
bool addLocation(const string& name);
bool addRoad(const string& source, const string& destination, double distance);
void displayNetwork() const;
void bfs(const string& start) const;
void dfs(const string& start) const;
bool isReachable(const string& source, const string& destination) const;
void shortestPath(const string& source, const string& destination) const;
void minimumSpanningTree() const;
```

### IndexModule
```cpp
void    insert(Parcel* parcel);
Parcel* searchBST(int trackingId) const;
Parcel* searchAVL(int trackingId) const;
void    displayBST() const;
void    displayAVL() const;
int     bstHeight() const;
int     avlHeight() const;
void    compareTrees() const;
```

---

## 🧠 Memory Management and Ownership

| Module | Owns | Must NOT delete |
|---|---|---|
| `RecordsModule` | All `Customer` and `Parcel` objects | — |
| `DispatchModule` | Its own queue, heap, stack and history nodes | `Parcel` objects |
| `IndexModule` | Its own BST and AVL nodes | `Parcel` objects |
| `NetworkModule` | Its own graph memory | — |

- `RecordsModule` is the **single owner** of every `Parcel`; all other modules store non-owning pointers.
- No duplicate `Parcel` objects are created.
- The `RecordsModule` object stays alive as long as other modules use its pointers.
- Every module frees the memory it owns in its destructor.

---

## ⚙️ Build and Run Instructions

### Requirements
- A C++ compiler with C++11 support (`g++` / MinGW)
- Git
- VS Code (recommended)

### Clone the repository
```bash
git clone https://github.com/yahya-masood/RouteWise.git
cd RouteWise
```

### Compile (all `.cpp` files together)
```bash
g++ -std=c++11 -Wall -o routewise \
    src/main.cpp \
    src/Records/CustomerList.cpp src/Records/HashTable.cpp src/Records/RecordsModule.cpp \
    src/Dispatch/Queue.cpp src/Dispatch/Heap.cpp src/Dispatch/Stack.cpp \
    src/Dispatch/HistoryList.cpp src/Dispatch/DispatchModule.cpp \
    src/Network/Graph.cpp src/Network/NetworkModule.cpp \
    src/Index/BST.cpp src/Index/AVL.cpp src/Index/IndexModule.cpp
```

### Run
```bash
# Linux / macOS
./routewise

# Windows
routewise.exe
```

### Compile a single module while developing
Each member can test their own module with a temporary test file kept outside the repository, for example:
```bash
g++ -std=c++11 -Wall -o test_records test_records.cpp src/Records/*.cpp
```

---

## 🖥️ Main Menu

```text
=========================================
        ROUTEWISE DELIVERY SYSTEM
=========================================
 1. Register Customer
 2. Register Parcel
 3. Search Parcel
 4. Add Normal Delivery Request
 5. Add Urgent Delivery Request
 6. Process Next Delivery
 7. Mark Parcel as Delivered
 8. Undo Last Operation
 9. Display Pending Deliveries
10. Display Parcel Records
11. Display City Network
12. BFS Network Traversal
13. DFS Network Traversal
14. Find Shortest Delivery Route
15. Generate Minimum Delivery Network
16. Compare BST and AVL Performance
17. Display System Statistics
18. Exit
```

| Menu Option | Module Used | Data Structure |
|---|---|---|
| 1, 2, 3, 10 | Records | Linked list, hash table |
| 4, 6 | Dispatch | Queue / heap |
| 5, 6 | Dispatch | Heap |
| 7, 8, 9 | Dispatch | History list, stack |
| 3, 16 | Index | BST, AVL tree |
| 11 | Network | Graph (list + matrix) |
| 12, 13 | Network | BFS (queue), DFS |
| 14 | Network | Dijkstra |
| 15 | Network | Prim (MST) |
| 17 | All | Statistics |

### Example Route Output
```text
Source: Warehouse
Destination: Airport

Recommended Route:
Warehouse -> City Center -> University -> Airport

Total Distance: 18 km
```

---

## 🗂️ Sample Dataset

The project is **not hard-coded** to the demonstration data; any customers, parcels and roads can be entered through the menu. A sample city network used for demonstration:

**Locations:** Warehouse, City Center, University, Hospital, Airport, Railway Station, Industrial Area, Residential Area

Sample data files are stored in the [`data/`](data/) folder.

The required demonstration covers:

- multiple customers and parcels with different priorities,
- normal and urgent dispatch with correct ordering,
- parcel lookup through the hash table,
- undo of a recent operation,
- BST vs AVL height comparison,
- BFS and DFS traversal,
- shortest-path calculation,
- minimum spanning tree generation.

---

## ⏱️ Time Complexity

*V = locations, E = roads, n = number of records.*

| Operation | Structure | Time Complexity |
|---|---|---|
| Parcel lookup by tracking ID | Hash table (probing) | O(1) average, O(n) worst |
| Customer insert at head | Linked list | O(1) |
| Customer search | Linked list | O(n) |
| Enqueue / dequeue normal request | Queue | O(1) |
| Insert urgent request | Heap | O(log n) |
| Extract highest-priority request | Heap | O(log n) |
| Push / pop undo operation | Stack | O(1) |
| Add to history | Linked list | O(1) with tail pointer (O(n) without) |
| Insert / search | BST | O(log n) average, O(n) worst |
| Insert / search | AVL tree | O(log n) worst case |
| BFS / DFS | Adjacency list | O(V + E) |
| BFS / DFS | Adjacency matrix | O(V²) |
| Shortest path | Dijkstra (array-based) | O(V²) |
| Minimum spanning tree | Prim (array-based) | O(V²) |

> The exact figures for list/array-based variants depend on the final implementation in each file and will be confirmed before submission.

---

## 📸 Screenshots

Screenshots are stored in the [`screenshots/`](screenshots/) folder.

| Feature | Screenshot |
|---|---|
| Main menu | `screenshots/menu.png` |
| Parcel registration | `screenshots/register_parcel.png` |
| Priority dispatching | `screenshots/dispatch.png` |
| Tracking lookup | `screenshots/tracking_lookup.png` |
| Undo operation | `screenshots/undo.png` |
| BST vs AVL comparison | `screenshots/bst_avl_compare.png` |
| BFS / DFS traversal | `screenshots/traversal.png` |
| Route optimization | `screenshots/shortest_path.png` |
| Minimum spanning tree | `screenshots/mst.png` |

*(Images will be added after final testing.)*

---

## 📝 Coding Standards

The team writes simple, beginner-friendly C++ that every member can explain in the viva:

- `using namespace std;` with plain `string`, `cout`, `cin` — no `std::` prefixes and no custom namespaces.
- Simple `enum` (not `enum class`).
- Basic classes, structs, arrays, pointers and dynamic memory only.
- No templates, smart pointers or lambda functions.
- C++11 compatible.
- Header (`.h`) files hold declarations; source (`.cpp`) files hold definitions.
- Include guards in every header; `.cpp` files are never included in other files.
- Exactly one `main()` in the whole project.

---

## 🔀 Git Workflow

- Single repository: **RouteWise**, single branch: **main** (no feature branches).
- Each member edits **only their own assigned files**.

```bash
git pull origin main
git add src/<YourFolder>/<YourFiles>
git commit -m "Describe your change"
git push origin main
```

Only one member pushes at a time.

---

## 🚀 Optional Enhancements

Possible additions after the core structures are complete:

- Persistent file storage between runs
- Administrator and dispatcher login roles
- Visual display of the road network
- Delivery statistics and reports
- Export of completed-delivery records

---

## 🙏 Acknowledgements

- **Course:** CL2001 — Data Structures Lab, FAST-NUCES
- **Team:** Yahya, Awaiz, Sami, Ibtasam

---

<p align="center"><b>RouteWise</b> — built with custom data structures, one delivery at a time. 🚚</p>
