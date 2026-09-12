/**
 * @file history.h
 * @brief Completed incident audit history interface with linked list storage, sorting, and searching.
 */

#ifndef HISTORY_H
#define HISTORY_H

#include "common.h"
#include "incident.h"

/**
 * @brief Represents a completed incident audit record.
 */
typedef struct {
    Incident incident;
    int assigned_vehicle_id;
    int response_time_mins;
    time_t resolution_time;
} HistoryRecord;

/**
 * @brief Node in the History Linked List.
 */
typedef struct HistoryNode {
    HistoryRecord record;
    struct HistoryNode* next;
} HistoryNode;

/**
 * @brief Singly Linked List storing resolved/completed incident records.
 */
typedef struct {
    HistoryNode* head;
    int count;
} HistoryList;

/* Function Declarations */

/**
 * @brief Creates an empty completed incident history list.
 */
HistoryList* history_create(void);

/**
 * @brief Frees the history list and all nodes.
 */
void history_destroy(HistoryList* history);

/**
 * @brief Appends a completed incident record to history.
 */
bool history_add_record(HistoryList* history, Incident incident, int vehicle_id, int response_time_mins);

/**
 * @brief Searches for a completed record by incident ID using Linear Search.
 */
HistoryNode* history_search_by_id(const HistoryList* history, int incident_id);

/**
 * @brief Sorts the completed incident history list by response time using MergeSort.
 */
void history_sort_by_response_time(HistoryList* history);

/**
 * @brief Sorts the history list by priority score.
 */
void history_sort_by_priority(HistoryList* history);

/**
 * @brief Displays all completed incident records in tabular format.
 */
void history_display_all(const HistoryList* history);

#endif /* HISTORY_H */
