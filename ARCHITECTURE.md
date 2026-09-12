# Architecture Specification
## Intelligent Emergency Response & Dispatch Management System

---

## 1. Project Objective
The **Intelligent Emergency Response & Dispatch Management System** is a modular C-based command-and-control simulation designed for emergency services (Ambulance, Fire, Police). The system receives emergency incident reports, prioritizes them dynamically using a Binary Max-Heap Priority Queue, calculates optimal emergency vehicle dispatch routes across a weighted city road network using Dijkstra's algorithm, assigns available units, tracks incident lifecycles, and logs resolution metrics for post-incident reporting.

---

## 2. Scope of the First 50% Prototype
This first milestone establishes the foundation and architecture of the core software system:

- **Architectural Skeleton & Types**: Modular separation of concerns using C header (`.h`) and implementation (`.c`) files, clean type definitions (`struct`, `enum`), and memory management boundaries.
- **Data Structure Layouts**: Concrete memory specifications for Max-Heap Priority Queue, Adjacency List Graph, Doubly/Singly Linked Lists, and Record Storage.
- **Core Interface Contracts**: Function prototypes and stubs for incident management, vehicle tracking, graph representation, dispatch orchestration, and historical logging.
- **Verification Harness**: Standard GCC-compliant compilation setup verified across all modular translation units.

---

## 3. Data Structures & Justification

| Data Structure | Feature / Purpose | Why Appropriate & Justification |
| :--- | :--- | :--- |
| **Max-Heap (Binary Heap)** | Emergency Priority Queue (`incident.h`) | Emergency requests arrive asynchronously but must be served strictly by urgency level (e.g., Critical Fire vs Low Priority Disturbance). A Max-Heap guarantees **$O(\log N)$ insertion** and **$O(\log N)$ extraction** of the highest priority incident, outperforming flat arrays or linked lists ($O(N)$ extraction/insertion). |
| **Adjacency List** | Road Network Graph (`graph.h`) | City road networks are sparse graphs (intersections typically connect to 2–4 adjacent roads). An Adjacency List requires **$O(V + E)$ space**, avoiding the **$O(V^2)$ memory footprint** of an Adjacency Matrix while allowing fast edge traversal during pathfinding. |
| **Singly Linked List** | Vehicle Registry (`vehicle.h`) | The number of active emergency vehicles changes dynamically (registration, retirement). A Linked List enables **$O(1)$ dynamic insertion and removal** without memory reallocation or capacity limits associated with fixed-size arrays. |
| **Incident Array** | Incident Records & Analysis (`sort_search.h`) | Flat array of incident records for linear search lookup and in-place Bubble Sort ordering. |
| **C Structures (`struct`)** | Domain Modeling (`common.h`, all) | Encapsulates heterogeneous fields (ID, location, status enums, coordinates, timestamps) into structured, readable data types mimicking real-world entities. |

---

## 4. Algorithms & Justification

| Algorithm | Feature / Purpose | Why Appropriate & Justification |
| :--- | :--- | :--- |
| **Binary Heap Sift-Up / Sift-Down** | Heap Rebalancing (`incident.h`) | Maintains the Max-Heap invariant after insertion ($O(\log N)$ sift-up) and extraction ($O(\log N)$ sift-down), ensuring the root element always holds the highest priority incident. |
| **Dijkstra's Shortest Path Algorithm** | Optimal Route Calculation (`graph.h` ONLY) | Computes the shortest travel path from vehicle location nodes to incident nodes in $O(V^2)$ time. Strictly belongs to `graph.c` / `graph.h`. |
| **Nearest Available Vehicle Search** | Unit Selection (`vehicle.h`) | Iterates through registered units of the matching vehicle type currently `VEHICLE_AVAILABLE`, selecting the unit with minimum travel distance. |
| **Bubble Sort (Optimized)** | Incident Record Ordering (`sort_search.h`) | Sorts an array of incident records by Priority Score descending (with ID ascending tie-breaker) using adjacent swaps and early-exit optimization ($O(N^2)$ worst/avg, $O(N)$ best). |
| **Linear Search** | Incident Lookup by ID (`sort_search.h`) | Sequentially searches an array of incidents to find a record matching a specific Incident ID ($O(N)$ worst/avg, $O(1)$ best). |

---

## 5. Module Responsibilities

```
                      +-------------------+
                      |   main.c (CLI)    |
                      +---------+---------+
                                |
                                v
                      +-------------------+
                      |    dispatch.c     |
                      +----+----+----+----+
                           |    |    |
         +-----------------+    |    +-----------------+
         |                      |                      |
         v                      v                      v
+------------------+  +------------------+  +------------------+
|    incident.c    |  |    vehicle.c     |  |     graph.c      |
|  (Priority Heap) |  |  (Unit Registry) |  |  (Road Network & |
+------------------+  +------------------+  |    Dijkstra)     |
                                            +------------------+
                                                       ^
                                                       | (Resolved Logs)
                                              +--------+---------+
                                              |   sort_search.c  |
                                              | (Bubble Sort &   |
                                              |  Linear Search)  |
                                              +------------------+
```

1. **`common.h`**: Holds core system constants, shared enums (`IncidentPriority`, `IncidentStatus`, `VehicleType`, `VehicleStatus`), and standard utilities.
2. **`incident.c / incident.h`**: Manages incident creation, priority score evaluation, and the Max-Heap Priority Queue.
3. **`vehicle.c / vehicle.h`**: Manages emergency unit inventory (linked list), unit status updates, and vehicle type filtering.
4. **`graph.c / graph.h`**: Constructs the city road graph (Adjacency List) and executes Dijkstra's shortest path search algorithm exclusively.
5. **`sort_search.c / sort_search.h`**: Implements Bubble Sort for ordering incident arrays and Linear Search for finding incidents by ID.
6. **`dispatch.c / dispatch.h`**: Orchestrates dispatch lifecycle by popping highest-priority incidents, requesting Dijkstra routes from `graph.c`, finding nearest idle units from `vehicle.c`, and archiving completed cases.
7. **`history.c / history.h`**: Exclusively stores completed incident logs and supports history record sorting and searching.
8. **`main.c`**: Interactive CLI menu and test harness.

---

## 6. Data Flow

```
[User Report] 
      │
      ▼
1. incident_create() ──────► Calculate Priority Score (calculate_priority_score)
                                    │
                                    ▼
2. pq_insert() ────────────► Insert into Max-Heap Priority Queue (Sift-Up)
                                    │
                                    ▼
3. dispatch_process() ─────► Extract highest priority incident (pq_extract_max via Sift-Down)
                                    │
                                    ▼
4. dijkstra() ─────────────► Compute shortest path distances in graph.c
                                    │
                                    ▼
5. vehicle_find_nearest() ─► Match available idle vehicle with shortest travel time
                                    │
                                    ▼
6. bubble_sort_incidents() ──► Order Incident Array by Priority Score
                                    │
                                    ▼
7. linear_search_incident() ─► Search Incident Array by ID
```

---

## 7. Proposed File Structure

```
d:\DS\CP\
├── ARCHITECTURE.md          # Comprehensive architecture & design document
├── include/                 # Header files (declarations, enums, structs)
│   ├── common.h             # System constants, enums, shared types
│   ├── incident.h           # Incident structure & Max-Heap Priority Queue interface
│   ├── vehicle.h            # Vehicle structure & Linked List registry interface
│   ├── graph.h              # Adjacency list road network & Dijkstra interface
│   ├── sort_search.h        # Bubble Sort & Linear Search interfaces
│   ├── dispatch.h           # Dispatch engine coordinator interface
│   └── history.h            # Incident history logging interface
└── src/                     # Implementation source files
    ├── main.c               # System CLI driver harness
    ├── incident.c           # Priority Queue (Binary Max-Heap) & incident functions
    ├── vehicle.c            # Vehicle management & lookup functions
    ├── graph.c              # Graph construction & Dijkstra pathfinding functions
    ├── sort_search.c        # Optimized Bubble Sort & Linear Search implementations
    ├── dispatch.c           # Core dispatch coordinator logic
    └── history.c            # History linked list, sorting & searching (NO Dijkstra)
```

---

## 8. Development Roadmap

- **Phase 1 (COMPLETE)**: Incident Management + Binary Max-Heap Priority Queue.
- **Phase 2 (COMPLETE)**: Vehicle Management (Singly Linked List registry) + Vehicle Matching.
- **Phase 3 (COMPLETE)**: City Road Network Graph (Adjacency List) + Dijkstra's Algorithm in `graph.c`.
- **Phase 4 (CURRENT)**: Dedicated Sorting & Searching module (Bubble Sort & Linear Search).
- **Phase 5**: Full Dispatch System Integration.
