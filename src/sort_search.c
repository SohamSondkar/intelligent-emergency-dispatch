/**
 * @file sort_search.c
 * @brief Implementation of Bubble Sort and Linear Search for Incident records.
 *
 * ALGORITHM 1: BUBBLE SORT
 * - Concept: Repeatedly passes through an array, compares adjacent elements, and swaps
 *   them if they are out of order.
 * - Sort Criteria: Priority Score descending (highest priority first).
 * - Tie-Breaker: Incident ID ascending (earlier ID first when priority scores match).
 * - Optimization: Uses an early-exit 'swapped' flag. If a pass completes with zero swaps,
 *   the array is already sorted and iteration terminates immediately.
 * - Time Complexity:
 *   - Worst-case  : O(N^2) (Array reverse sorted)
 *   - Average-case: O(N^2)
 *   - Best-case   : O(N)   (Array already sorted, early-exit on pass 1)
 * - Space Complexity: O(1) in-place auxiliary space.
 *
 * ALGORITHM 2: LINEAR SEARCH
 * - Concept: Checks each element sequentially from index 0 to index N-1 until the target
 *   Incident ID is located or the array ends.
 * - Time Complexity:
 *   - Best-case   : O(1) (Target is at index 0)
 *   - Worst-case  : O(N) (Target is at last index or absent)
 *   - Average-case: O(N)
 * - Space Complexity: O(1) auxiliary space.
 */

#include "sort_search.h"

void bubble_sort_incidents(Incident arr[], int n) {
    if (!arr || n <= 1) return;

    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;

        for (int j = 0; j < n - 1 - i; j++) {
            bool should_swap = false;

            /* Compare adjacent elements for descending Priority Score */
            if (arr[j].priority_score < arr[j + 1].priority_score) {
                should_swap = true;
            } 
            /* Tie-breaker: If priority scores are equal, sort by Incident ID ascending */
            else if (arr[j].priority_score == arr[j + 1].priority_score) {
                if (arr[j].id > arr[j + 1].id) {
                    should_swap = true;
                }
            }

            if (should_swap) {
                /* Swap adjacent elements */
                Incident temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = true;
            }
        }

        /* Early-exit optimization: Terminate if pass completed without any swaps */
        if (!swapped) break;
    }
}

int linear_search_incident(const Incident arr[], int n, int incident_id) {
    if (!arr || n <= 0) return -1;

    for (int i = 0; i < n; i++) {
        if (arr[i].id == incident_id) {
            return i; /* Target found at index i */
        }
    }

    return -1; /* Target not found */
}

void print_incident_array(const Incident arr[], int n, const char* title) {
    if (!arr) return;

    printf("\n=========================================================================\n");
    printf(" %s (Total Records: %d)\n", title, n);
    printf("=========================================================================\n");
    if (n == 0) {
        printf(" [Array is empty]\n");
    } else {
        printf(" %-5s | %-5s | %-25s | %-10s | %-12s\n",
               "Index", "ID", "Emergency Type", "Severity", "Priority Score");
        printf(" -------------------------------------------------------------------------\n");
        for (int i = 0; i < n; i++) {
            const char* sev_str = "UNKNOWN";
            switch (arr[i].severity) {
                case PRIORITY_CRITICAL: sev_str = "CRITICAL"; break;
                case PRIORITY_HIGH:     sev_str = "HIGH"; break;
                case PRIORITY_MEDIUM:   sev_str = "MEDIUM"; break;
                case PRIORITY_LOW:      sev_str = "LOW"; break;
            }
            printf(" [%-3d] | %-5d | %-25s | %-10s | %-12d\n",
                   i,
                   arr[i].id,
                   arr[i].emergency_type,
                   sev_str,
                   arr[i].priority_score);
        }
    }
    printf("=========================================================================\n\n");
}
