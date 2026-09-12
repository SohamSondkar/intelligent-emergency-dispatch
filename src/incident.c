/**
 * @file incident.c
 * @brief Implementation of Incident Management and Binary Max-Heap Priority Queue.
 *
 * DATA STRUCTURE: Binary Max-Heap
 * - Implemented using a dynamic array.
 * - Array representation of Complete Binary Tree:
 *   - Root is at index 0.
 *   - Parent of element at index i: (i - 1) / 2
 *   - Left child of element at index i: 2 * i + 1
 *   - Right child of element at index i: 2 * i + 2
 * - Invariant: Every parent node's priority score is >= its children's priority scores.
 *
 * ALGORITHMS:
 * - Sift-Up (Bubble-Up): O(log N) time. Used after inserting a new node at the end.
 * - Sift-Down (Bubble-Down): O(log N) time. Used after extracting the root node.
 * - Tie-Breaking: If two incidents have equal priority scores, the one with the smaller ID
 *   (earlier arrival) takes precedence, ensuring deterministic execution.
 */

#include "incident.h"

/* Static helper functions for internal heap rebalancing */
static void sift_up(PriorityQueue* pq, int index);
static void sift_down(PriorityQueue* pq, int index);

int calculate_priority_score(IncidentPriority severity, int people_affected) {
    int severity_weight = 0;
    switch (severity) {
        case PRIORITY_CRITICAL: severity_weight = 1000; break;
        case PRIORITY_HIGH:     severity_weight = 500;  break;
        case PRIORITY_MEDIUM:   severity_weight = 200;  break;
        case PRIORITY_LOW:      severity_weight = 50;   break;
        default:                severity_weight = 0;    break;
    }
    return severity_weight + (people_affected * 50);
}

Incident create_incident(int id, const char* emergency_type, IncidentPriority severity, 
                        int people_affected, int location_node) {
    Incident inc;
    inc.id = id;
    strncpy(inc.emergency_type, emergency_type, MAX_NAME_LEN - 1);
    inc.emergency_type[MAX_NAME_LEN - 1] = '\0';
    inc.severity = severity;
    inc.people_affected = people_affected;
    inc.location_node = location_node;
    inc.priority_level = severity;
    inc.priority_score = calculate_priority_score(severity, people_affected);
    inc.status = STATUS_PENDING;
    inc.report_time = time(NULL);
    return inc;
}

bool is_higher_priority(const Incident* a, const Incident* b) {
    if (!a || !b) return false;

    /* Primary criteria: Priority Score */
    if (a->priority_score != b->priority_score) {
        return a->priority_score > b->priority_score;
    }

    /* Deterministic Tie-Breaker: Lower Incident ID (Earlier Arrival) takes precedence */
    return a->id < b->id;
}

PriorityQueue* pq_create(int capacity) {
    if (capacity <= 0) capacity = 10; /* Default safe minimum capacity */

    PriorityQueue* pq = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    if (!pq) {
        fprintf(stderr, "Error: Memory allocation failed for PriorityQueue.\n");
        return NULL;
    }

    pq->elements = (Incident*)malloc(sizeof(Incident) * capacity);
    if (!pq->elements) {
        fprintf(stderr, "Error: Memory allocation failed for PriorityQueue elements.\n");
        free(pq);
        return NULL;
    }

    pq->capacity = capacity;
    pq->size = 0;
    return pq;
}

void pq_destroy(PriorityQueue* pq) {
    if (pq) {
        if (pq->elements) {
            free(pq->elements);
        }
        free(pq);
    }
}

/**
 * @brief Sift-up operation to restore Max-Heap property after insertion.
 * Time Complexity: O(log N)
 */
static void sift_up(PriorityQueue* pq, int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (is_higher_priority(&pq->elements[index], &pq->elements[parent])) {
            /* Swap current node with parent node */
            Incident temp = pq->elements[index];
            pq->elements[index] = pq->elements[parent];
            pq->elements[parent] = temp;
            
            /* Move up to parent index */
            index = parent;
        } else {
            break; /* Heap property satisfied */
        }
    }
}

/**
 * @brief Sift-down operation to restore Max-Heap property after extraction.
 * Time Complexity: O(log N)
 */
static void sift_down(PriorityQueue* pq, int index) {
    int max_idx = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    /* Check if left child has higher priority than current maximum */
    if (left < pq->size && is_higher_priority(&pq->elements[left], &pq->elements[max_idx])) {
        max_idx = left;
    }

    /* Check if right child has higher priority than current maximum */
    if (right < pq->size && is_higher_priority(&pq->elements[right], &pq->elements[max_idx])) {
        max_idx = right;
    }

    /* If current node is not the highest priority, swap and continue sifting down */
    if (index != max_idx) {
        Incident temp = pq->elements[index];
        pq->elements[index] = pq->elements[max_idx];
        pq->elements[max_idx] = temp;

        sift_down(pq, max_idx);
    }
}

bool pq_insert(PriorityQueue* pq, Incident incident) {
    if (!pq) return false;

    /* Dynamic array expansion if heap capacity is reached */
    if (pq->size >= pq->capacity) {
        int new_capacity = pq->capacity * 2;
        Incident* new_elements = (Incident*)realloc(pq->elements, sizeof(Incident) * new_capacity);
        if (!new_elements) {
            fprintf(stderr, "Error: Dynamic reallocation failed for PriorityQueue.\n");
            return false;
        }
        pq->elements = new_elements;
        pq->capacity = new_capacity;
    }

    /* Step 1: Place new incident at the end of the heap */
    pq->elements[pq->size] = incident;
    int current_index = pq->size;
    pq->size++;

    /* Step 2: Sift-up to restore Max-Heap invariant */
    sift_up(pq, current_index);

    return true;
}

bool pq_extract_max(PriorityQueue* pq, Incident* out_incident) {
    if (!pq || pq->size == 0 || !out_incident) return false;

    /* Step 1: Root holds the highest priority incident */
    *out_incident = pq->elements[0];

    /* Step 2: Replace root with the last element in the heap */
    pq->elements[0] = pq->elements[pq->size - 1];
    pq->size--;

    /* Step 3: Sift-down to restore Max-Heap invariant */
    if (pq->size > 0) {
        sift_down(pq, 0);
    }

    return true;
}

bool pq_peek(const PriorityQueue* pq, Incident* out_incident) {
    if (!pq || pq->size == 0 || !out_incident) return false;
    *out_incident = pq->elements[0];
    return true;
}

bool pq_is_empty(const PriorityQueue* pq) {
    return (!pq || pq->size == 0);
}

void pq_print(const PriorityQueue* pq) {
    if (!pq) return;
    printf("\n=========================================================================\n");
    printf(" BINARY MAX-HEAP PRIORITY QUEUE STATUS (Size: %d / Capacity: %d)\n", pq->size, pq->capacity);
    printf("=========================================================================\n");
    if (pq->size == 0) {
        printf(" [Queue is empty]\n");
    } else {
        printf(" %-5s | %-25s | %-10s | %-15s | %-12s\n", 
               "ID", "Emergency Type", "Severity", "People Affected", "Priority Score");
        printf(" -------------------------------------------------------------------------\n");
        for (int i = 0; i < pq->size; i++) {
            const char* sev_str = "UNKNOWN";
            switch (pq->elements[i].severity) {
                case PRIORITY_CRITICAL: sev_str = "CRITICAL"; break;
                case PRIORITY_HIGH:     sev_str = "HIGH"; break;
                case PRIORITY_MEDIUM:   sev_str = "MEDIUM"; break;
                case PRIORITY_LOW:      sev_str = "LOW"; break;
            }
            printf(" %-5d | %-25s | %-10s | %-15d | %-12d",
                   pq->elements[i].id,
                   pq->elements[i].emergency_type,
                   sev_str,
                   pq->elements[i].people_affected,
                   pq->elements[i].priority_score);
            if (i == 0) printf("  <-- ROOT (Highest Priority)");
            printf("\n");
        }
    }
    printf("=========================================================================\n\n");
}
