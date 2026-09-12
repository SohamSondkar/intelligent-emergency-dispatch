/**
 * @file history.c
 * @brief Skeleton implementation for Incident History logging, searching, and sorting.
 */

#include "history.h"

HistoryList* history_create(void) {
    HistoryList* history = (HistoryList*)malloc(sizeof(HistoryList));
    if (!history) return NULL;
    history->head = NULL;
    history->count = 0;
    return history;
}

void history_destroy(HistoryList* history) {
    if (!history) return;
    HistoryNode* current = history->head;
    while (current) {
        HistoryNode* temp = current;
        current = current->next;
        free(temp);
    }
    free(history);
}

bool history_add_record(HistoryList* history, Incident incident, int vehicle_id, int response_time_mins) {
    if (!history) return false;
    HistoryNode* node = (HistoryNode*)malloc(sizeof(HistoryNode));
    if (!node) return false;

    node->record.incident = incident;
    node->record.assigned_vehicle_id = vehicle_id;
    node->record.response_time_mins = response_time_mins;
    node->record.resolution_time = time(NULL);
    node->next = history->head;
    history->head = node;
    history->count++;
    return true;
}

HistoryNode* history_search_by_id(const HistoryList* history, int incident_id) {
    if (!history) return NULL;
    HistoryNode* current = history->head;
    while (current) {
        if (current->record.incident.id == incident_id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void history_sort_by_response_time(HistoryList* history) {
    (void)history;
}

void history_sort_by_priority(HistoryList* history) {
    (void)history;
}

void history_display_all(const HistoryList* history) {
    if (!history) return;
    printf("--- Completed Incident History (Count: %d) ---\n", history->count);
    HistoryNode* current = history->head;
    while (current) {
        printf("Incident ID: %d | Assigned Unit: %d | Response Time: %d mins | Type: %s\n",
               current->record.incident.id,
               current->record.assigned_vehicle_id,
               current->record.response_time_mins,
               current->record.incident.emergency_type);
        current = current->next;
    }
}
