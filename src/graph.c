/**
 * @file graph.c
 * @brief Implementation of City Road Network Graph (Adjacency List) and Dijkstra's Shortest Path Algorithm.
 *
 * DATA STRUCTURE CONCEPT:
 * - Graph: Represents the city road network topology.
 * - Vertices (V): Intersections/junctions (Node 0, Node 1, ..., Node V-1).
 * - Edges (E): Physical roads connecting two intersections.
 * - Edge Weights: Travel distance (km) or travel time (minutes) on each road segment.
 *
 * WHY ADJACENCY LIST?
 * - City road networks are sparse graphs; each junction connects to only a few neighboring roads.
 * - Adjacency List stores edges dynamically per vertex, using O(V + E) memory space
 *   rather than O(V^2) matrix space.
 *
 * HOW DIJKSTRA'S ALGORITHM WORKS:
 * 1. Maintain dist[] array for minimum known distance from source, initialized to infinity (INF).
 * 2. Set dist[src] = 0 and parent[src] = -1.
 * 3. Loop V times:
 *    a. Find unvisited vertex 'u' with the minimum dist[u].
 *    b. Mark 'u' as visited (its shortest distance is now finalized).
 *    c. For each unvisited neighbor 'v' of 'u', relax edge (u, v):
 *       if (dist[u] + weight(u,v) < dist[v]), update dist[v] = dist[u] + weight(u,v)
 *       and set parent[v] = u.
 *
 * WHY IT GUARANTEES SHORTEST PATH:
 * - Greedy property: Since edge weights are non-negative, the unvisited vertex with the minimum
 *   tentative distance can never be reached via a shorter path through any other unvisited vertex.
 *
 * TIME COMPLEXITY:
 * - Array-based implementation: O(V^2) time complexity.
 * - Space complexity: O(V) auxiliary memory for dist, visited, and parent arrays.
 */

#include "graph.h"

Graph* graph_create(int num_vertices) {
    if (num_vertices <= 0) num_vertices = 10;

    Graph* graph = (Graph*)malloc(sizeof(Graph));
    if (!graph) {
        fprintf(stderr, "Error: Memory allocation failed for Graph struct.\n");
        return NULL;
    }

    graph->num_vertices = num_vertices;
    graph->adj_list = (EdgeNode**)calloc(num_vertices, sizeof(EdgeNode*));
    if (!graph->adj_list) {
        fprintf(stderr, "Error: Memory allocation failed for Graph adjacency list.\n");
        free(graph);
        return NULL;
    }

    return graph;
}

void graph_destroy(Graph* graph) {
    if (!graph) return;

    for (int i = 0; i < graph->num_vertices; i++) {
        EdgeNode* current = graph->adj_list[i];
        while (current != NULL) {
            EdgeNode* temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(graph->adj_list);
    free(graph);
}

void graph_add_edge(Graph* graph, int src, int dest, int weight, bool bidirectional) {
    if (!graph || src < 0 || src >= graph->num_vertices || dest < 0 || dest >= graph->num_vertices) {
        fprintf(stderr, "Error: Invalid vertex index (%d -> %d) for graph edge insertion.\n", src, dest);
        return;
    }

    /* Add edge from src to dest */
    EdgeNode* edge1 = (EdgeNode*)malloc(sizeof(EdgeNode));
    if (!edge1) return;
    edge1->target = dest;
    edge1->weight = weight;
    edge1->next = graph->adj_list[src];
    graph->adj_list[src] = edge1;

    /* Add reverse edge from dest to src if bidirectional road */
    if (bidirectional) {
        EdgeNode* edge2 = (EdgeNode*)malloc(sizeof(EdgeNode));
        if (!edge2) return;
        edge2->target = src;
        edge2->weight = weight;
        edge2->next = graph->adj_list[dest];
        graph->adj_list[dest] = edge2;
    }
}

void dijkstra(const Graph* graph, int src, int dist[], int parent[]) {
    if (!graph || src < 0 || src >= graph->num_vertices || !dist || !parent) return;

    int V = graph->num_vertices;
    bool* visited = (bool*)calloc(V, sizeof(bool));
    if (!visited) return;

    /* Step 1: Initialize distances, parent pointers, and visited states */
    for (int i = 0; i < V; i++) {
        dist[i] = INF_DISTANCE;
        parent[i] = -1;
        visited[i] = false;
    }

    dist[src] = 0; /* Distance from source to itself is 0 */

    /* Step 2: Main loop to find shortest paths to all vertices */
    for (int count = 0; count < V - 1; count++) {
        /* Find unvisited vertex with minimum tentative distance */
        int min_dist = INF_DISTANCE;
        int u = -1;

        for (int v = 0; v < V; v++) {
            if (!visited[v] && dist[v] < min_dist) {
                min_dist = dist[v];
                u = v;
            }
        }

        /* If remaining unvisited vertices are unreachable, terminate early */
        if (u == -1 || dist[u] == INF_DISTANCE) break;

        /* Mark vertex u as visited (finalized) */
        visited[u] = true;

        /* Relax all adjacent edges outgoing from u */
        EdgeNode* edge = graph->adj_list[u];
        while (edge != NULL) {
            int v = edge->target;
            int weight = edge->weight;

            if (!visited[v] && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u;
            }
            edge = edge->next;
        }
    }

    free(visited);
}

void print_shortest_path(int src, int dest, const int parent[], const int dist[]) {
    printf(" Route Calculation: Node %d -> Node %d\n", src, dest);
    if (dist[dest] >= INF_DISTANCE) {
        printf(" [!] No connected road route exists between Node %d and Node %d.\n", src, dest);
        return;
    }

    /* Trace path backwards from dest to src using parent[] array */
    int path[128];
    int count = 0;
    int curr = dest;

    while (curr != -1) {
        path[count++] = curr;
        if (curr == src) break;
        curr = parent[curr];
    }

    printf(" Shortest Distance: %d km\n", dist[dest]);
    printf(" Optimal Route    : ");
    for (int i = count - 1; i >= 0; i--) {
        printf("Node %d", path[i]);
        if (i > 0) printf(" -> ");
    }
    printf("\n");
}

void graph_print(const Graph* graph) {
    if (!graph) return;

    printf("\n=========================================================================\n");
    printf(" CITY ROAD NETWORK GRAPH (Adjacency List | %d Intersections)\n", graph->num_vertices);
    printf("=========================================================================\n");
    for (int i = 0; i < graph->num_vertices; i++) {
        printf(" Intersection [Node %d]:", i);
        EdgeNode* edge = graph->adj_list[i];
        if (!edge) {
            printf(" (No outgoing roads)");
        } else {
            while (edge != NULL) {
                printf(" -> Node %d (%d km)", edge->target, edge->weight);
                edge = edge->next;
            }
        }
        printf("\n");
    }
    printf("=========================================================================\n\n");
}
