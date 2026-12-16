# 🚨 Intelligent Emergency Response & Dispatch Management System

A modular C-based emergency response simulation designed to manage emergency incidents, prioritize requests, and coordinate ambulance, fire and police vehicle dispatch.

The system applies fundamental Data Structures and Algorithms to simulate how emergency services can prioritize incidents and identify suitable response units.

## 🎯 Project Overview

The system is designed around a command-and-control architecture that handles:

- Emergency incident registration and prioritization.
- Dynamic priority-based incident management.
- Emergency vehicle registration and availability tracking.
- City road network representation.
- Shortest-path route calculation.
- Incident sorting, searching and historical record management.

## ✨ Key Concepts

| Component | Data Structure / Algorithm |
|---|---|
| Incident Priority Queue | Binary Max-Heap |
| Vehicle Registry | Singly Linked List |
| City Road Network | Adjacency List Graph |
| Route Calculation | Dijkstra's Algorithm |
| Incident Sorting | Optimized Bubble Sort |
| Incident Lookup | Linear Search |
| Incident History | Record Storage and Linked List |

## 🏗️ System Architecture

The project follows a modular architecture, separating incident management, vehicle management, graph operations, dispatch coordination and historical logging.

```text
                 +-------------------+
                 |     main.c        |
                 |    CLI Driver     |
                 +---------+---------+
                           |
                           v
                 +-------------------+
                 |    dispatch.c     |
                 | Dispatch Engine   |
                 +---------+---------+
                           |
          +----------------+----------------+
          |                |                |
          v                v                v
    +-----------+    +-----------+    +-----------+
    | incident  |    |  vehicle  |    |   graph   |
    | Max-Heap  |    | Linked    |    | Dijkstra  |
    |           |    | List      |    |           |
    +-----------+    +-----------+    +-----------+
                           |
                           v
                 +-------------------+
                 |  sort_search.c    |
                 | Sorting & Search |
                 +-------------------+
```

## 🧠 Data Structures & Algorithms

### 1. Binary Max-Heap Priority Queue
- Maintains emergency incidents according to priority.
- Supports efficient insertion and extraction.
- Insertion: O(log N).
- Extraction: O(log N).

### 2. Singly Linked List
- Maintains a dynamically changing emergency vehicle registry.
- Supports vehicle registration, removal and status management.

### 3. Adjacency List Graph
- Represents the city's road network.
- Uses O(V + E) space.
- Supports efficient traversal of connected roads.

### 4. Dijkstra's Shortest Path Algorithm
- Calculates shortest routes across the weighted road network.
- Implemented in the dedicated graph module.
- Time complexity in the specified implementation: O(V²).

### 5. Sorting & Searching
- Optimized Bubble Sort for incident priority ordering.
- Linear Search for incident lookup by ID.

## 📁 Project Structure

```text
intelligent-emergency-dispatch/
│
├── ARCHITECTURE.md
├── include/
│   ├── common.h
│   ├── incident.h
│   ├── vehicle.h
│   ├── graph.h
│   ├── sort_search.h
│   ├── dispatch.h
│   └── history.h
│
└── src/
    ├── main.c
    ├── incident.c
    ├── vehicle.c
    ├── graph.c
    ├── sort_search.c
    ├── dispatch.c
    └── history.c
```

## 🚀 Development Progress

| Phase | Description | Status |
|---|---|---|
| Phase 1 | Incident Management and Max-Heap | Complete |
| Phase 2 | Vehicle Management and Matching | Complete |
| Phase 3 | Road Network Graph and Dijkstra | Complete |
| Phase 4 | Sorting and Searching Module | In Progress |
| Phase 5 | Full Dispatch System Integration | Planned |

## ⚙️ Technologies

- C Programming Language
- GCC Compiler
- Data Structures and Algorithms
- Modular Software Architecture

## 🎓 Project Objective

This project demonstrates the practical application of Data Structures and Algorithms in a real-world-inspired emergency response scenario.

It explores how priority queues, linked lists, graphs, shortest-path algorithms, sorting and searching can work together in a modular software system.

## 👨‍💻 Developer

**Soham Sondkar**

GitHub: [@SohamSondkar](https://github.com/SohamSondkar)

---

⭐ If you find this project interesting, consider giving the repository a star!
