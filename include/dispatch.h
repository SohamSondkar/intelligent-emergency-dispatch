/**
 * @file dispatch.h
 * @brief Dispatch Management Engine coordinator interface linking all modules.
 */

#ifndef DISPATCH_H
#define DISPATCH_H

#include "common.h"
#include "incident.h"
#include "vehicle.h"
#include "graph.h"
#include "history.h"

/**
 * @brief Main system state containing all core module data structures.
 */
typedef struct {
    PriorityQueue* incident_queue;
    VehicleList* vehicle_registry;
    Graph* road_network;
    HistoryList* incident_history;
} DispatchEngine;

/* Function Declarations */

/**
 * @brief Initializes the dispatch engine and all subsystem data structures.
 */
DispatchEngine* dispatch_engine_create(int max_incidents, int num_map_nodes);

/**
 * @brief Cleanly destroys the dispatch engine and all allocated subsystem resources.
 */
void dispatch_engine_destroy(DispatchEngine* engine);

/**
 * @brief Processes the highest priority incident currently pending in the queue.
 */
bool dispatch_process_next_incident(DispatchEngine* engine);

/**
 * @brief Manually assigns a specific vehicle to a specific incident.
 */
bool dispatch_assign_vehicle(DispatchEngine* engine, int incident_id, int vehicle_id);

/**
 * @brief Displays overall dispatch engine status summary.
 */
void dispatch_engine_status(const DispatchEngine* engine);

#endif /* DISPATCH_H */
