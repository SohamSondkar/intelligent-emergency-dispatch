/**
 * @file dispatch.c
 * @brief Skeleton implementation for the Dispatch Engine coordinator.
 */

#include "dispatch.h"

DispatchEngine* dispatch_engine_create(int max_incidents, int num_map_nodes) {
    DispatchEngine* engine = (DispatchEngine*)malloc(sizeof(DispatchEngine));
    if (!engine) return NULL;

    engine->incident_queue = pq_create(max_incidents);
    engine->vehicle_registry = vehicle_list_create();
    engine->road_network = graph_create(num_map_nodes);
    engine->incident_history = history_create();

    if (!engine->incident_queue || !engine->vehicle_registry || 
        !engine->road_network || !engine->incident_history) {
        dispatch_engine_destroy(engine);
        return NULL;
    }
    return engine;
}

void dispatch_engine_destroy(DispatchEngine* engine) {
    if (engine) {
        if (engine->incident_queue) pq_destroy(engine->incident_queue);
        if (engine->vehicle_registry) vehicle_list_destroy(engine->vehicle_registry);
        if (engine->road_network) graph_destroy(engine->road_network);
        if (engine->incident_history) history_destroy(engine->incident_history);
        free(engine);
    }
}

bool dispatch_process_next_incident(DispatchEngine* engine) {
    if (!engine || pq_is_empty(engine->incident_queue)) {
        return false;
    }

    Incident inc;
    if (pq_extract_max(engine->incident_queue, &inc)) {
        printf("[Dispatch Stub] Processing Incident ID: %d (%s)\n", inc.id, inc.emergency_type);
        return true;
    }
    return false;
}

bool dispatch_assign_vehicle(DispatchEngine* engine, int incident_id, int vehicle_id) {
    (void)engine;
    (void)incident_id;
    (void)vehicle_id;
    return false;
}

void dispatch_engine_status(const DispatchEngine* engine) {
    if (!engine) return;
    printf("\n=== DISPATCH ENGINE SYSTEM STATUS ===\n");
    printf("Pending Emergencies in Priority Queue: %d\n", engine->incident_queue ? engine->incident_queue->size : 0);
    printf("Registered Vehicles in Inventory: %d\n", engine->vehicle_registry ? engine->vehicle_registry->count : 0);
    printf("Intersections in Road Network: %d\n", engine->road_network ? engine->road_network->num_vertices : 0);
    printf("Logged Completed Incidents: %d\n", engine->incident_history ? engine->incident_history->count : 0);
    printf("=====================================\n\n");
}
