/**
 * @file sort_search.h
 * @brief Dedicated sorting and searching module for Incident records.
 */

#ifndef SORT_SEARCH_H
#define SORT_SEARCH_H

#include "common.h"
#include "incident.h"

/**
 * @brief Sorts an array of Incident records in descending order of Priority Score using Bubble Sort.
 * Tie-breaker: If priority scores are equal, sorts by Incident ID in ascending order.
 * Includes early-termination optimization using a 'swapped' flag.
 *
 * @param arr Array of Incident records to sort.
 * @param n Number of elements in the array.
 */
void bubble_sort_incidents(Incident arr[], int n);

/**
 * @brief Searches an array of Incident records for a target Incident ID using Linear Search.
 *
 * @param arr Array of Incident records.
 * @param n Number of elements in the array.
 * @param incident_id Target Incident ID to locate.
 * @return Index of the matching incident if found, or -1 if not found.
 */
int linear_search_incident(const Incident arr[], int n, int incident_id);

/**
 * @brief Displays an array of Incident records in formatted tabular structure.
 */
void print_incident_array(const Incident arr[], int n, const char* title);

#endif /* SORT_SEARCH_H */
