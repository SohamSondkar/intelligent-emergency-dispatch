/**
 * @file incident.h
 * @brief Incident data structure and Binary Max-Heap Priority Queue interface.
 */

#ifndef INCIDENT_H
#define INCIDENT_H

#include "common.h"

/**
 * @brief Structure representing an emergency incident.
 */
typedef struct {
    int id;                                 /* Unique Incident ID */
    char emergency_type[MAX_NAME_LEN];      /* Type of emergency (e.g. "Cardiac Emergency", "Building Fire") */
    IncidentPriority severity;              /* Severity level (CRITICAL, HIGH, MEDIUM, LOW) */
    int people_affected;                    /* Number of people affected/injured */
    int location_node;                      /* Graph intersection/node ID */
    int priority_score;                     /* Calculated composite urgency score */
    IncidentPriority priority_level;        /* Priority level classification */
    IncidentStatus status;                  /* Current lifecycle status */
    time_t report_time;                     /* Arrival timestamp */
} Incident;

/**
 * @brief Binary Max-Heap Priority Queue structure for Emergency Incidents.
 * 
 * Arranged as a 0-indexed complete binary tree stored in a contiguous array:
 * - Parent of node i:     (i - 1) / 2
 * - Left child of node i:  2 * i + 1
 * - Right child of node i: 2 * i + 2
 */
typedef struct {
    Incident* elements;                     /* Dynamic array of incidents */
    int capacity;                           /* Maximum capacity of the heap */
    int size;                               /* Current number of elements in the heap */
} PriorityQueue;

/* Function Declarations */

/**
 * @brief Creates and initializes an Incident structure with calculated priority score.
 */
Incident create_incident(int id, const char* emergency_type, IncidentPriority severity, 
                        int people_affected, int location_node);

/**
 * @brief Calculates dynamic priority score based on severity and people affected.
 * Formula: Priority Score = (Severity Weight * 1000) + (People Affected * 50)
 */
int calculate_priority_score(IncidentPriority severity, int people_affected);

/**
 * @brief Compares two incidents to determine priority order.
 * @return true if incident 'a' has strictly higher priority than 'b'.
 * Uses incident ID as a deterministic tie-breaker if priority scores are equal.
 */
bool is_higher_priority(const Incident* a, const Incident* b);

/**
 * @brief Allocates and initializes a Binary Max-Heap Priority Queue.
 */
PriorityQueue* pq_create(int capacity);

/**
 * @brief Safely frees all memory associated with the Priority Queue.
 */
void pq_destroy(PriorityQueue* pq);

/**
 * @brief Inserts an incident into the Max-Heap Priority Queue.
 * Rebalances heap in O(log N) using sift-up.
 */
bool pq_insert(PriorityQueue* pq, Incident incident);

/**
 * @brief Extracts the highest-priority incident from the Max-Heap Priority Queue.
 * Rebalances heap in O(log N) using sift-down.
 */
bool pq_extract_max(PriorityQueue* pq, Incident* out_incident);

/**
 * @brief Peeks at the highest-priority incident without removing it.
 */
bool pq_peek(const PriorityQueue* pq, Incident* out_incident);

/**
 * @brief Checks if the Priority Queue is empty.
 */
bool pq_is_empty(const PriorityQueue* pq);

/**
 * @brief Displays the current state of the Priority Queue (array and level representation).
 */
void pq_print(const PriorityQueue* pq);

#endif /* INCIDENT_H */
