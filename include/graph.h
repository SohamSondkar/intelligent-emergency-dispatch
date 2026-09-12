/**
 * @file graph.h
 * @brief City Road Network Graph representation (Adjacency List) and Dijkstra pathfinding interface.
 */

#ifndef GRAPH_H
#define GRAPH_H

#include "common.h"

/**
 * @brief Node in an Adjacency List representing a road edge.
 */
typedef struct EdgeNode {
    int target;                 /* Destination junction/node ID */
    int weight;                 /* Road distance / travel cost in kilometers */
    struct EdgeNode* next;      /* Pointer to next adjacent road edge */
} EdgeNode;

/**
 * @brief Adjacency List graph representing the city emergency road network.
 *
 * DATA STRUCTURE: Adjacency List
 * - Array of head pointers to EdgeNode linked lists, indexed by node ID (0 to num_vertices - 1).
 * - Why appropriate: City road networks are sparse (each intersection connects to 2–4 roads).
 * - Memory footprint: O(V + E) compared to O(V^2) for an Adjacency Matrix.
 */
typedef struct {
    int num_vertices;           /* Total number of intersections/junctions in city map */
    EdgeNode** adj_list;        /* Array of pointers to adjacency lists */
} Graph;

/* Function Declarations */

/**
 * @brief Allocates and initializes a Graph with V vertices.
 */
Graph* graph_create(int num_vertices);

/**
 * @brief Safely frees all memory associated with the graph and edge nodes.
 */
void graph_destroy(Graph* graph);

/**
 * @brief Adds a weighted road edge between src and dest nodes.
 */
void graph_add_edge(Graph* graph, int src, int dest, int weight, bool bidirectional);

/**
 * @brief Computes shortest path travel distances from a source node using Dijkstra's algorithm.
 *
 * ALGORITHM: Dijkstra's Shortest Path (O(V^2) implementation)
 * - Given a source node, maintains a tentative distance array dist[] initialized to INF.
 * - Iteratively picks the unvisited node with minimum tentative distance, marks it visited,
 *   and relaxes all its outgoing adjacent edges.
 * - Records predecessor nodes in parent[] array for path reconstruction.
 */
void dijkstra(const Graph* graph, int src, int dist[], int parent[]);

/**
 * @brief Reconstructs and prints the shortest path route sequence from src to dest node.
 */
void print_shortest_path(int src, int dest, const int parent[], const int dist[]);

/**
 * @brief Displays the full adjacency list structure of the road network.
 */
void graph_print(const Graph* graph);

#endif /* GRAPH_H */
