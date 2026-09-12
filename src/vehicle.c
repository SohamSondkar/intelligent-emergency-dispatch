/**
 * @file vehicle.c
 * @brief Implementation of Vehicle Management using Singly Linked List and Vehicle Matching.
 *
 * DATA STRUCTURE CHOICE: Singly Linked List
 * - A Singly Linked List is chosen for vehicle registry because vehicle inventory is dynamic.
 * - Units may be added or removed without requiring contiguous array reallocation.
 * - Nodes store vehicle data and a pointer to the next node in dynamic heap memory.
 *
 * FILTERING MECHANISM:
 * - When an incident occurs, get_required_vehicle_type() maps the emergency description to a VehicleType enum.
 * - vehicle_find_nearest_available() traverses the list, checking two explicit conditions:
 *   1. Node's vehicle type matches the required type.
 *   2. Node's vehicle status is strictly VEHICLE_AVAILABLE.
 * - Units in DISPATCHED, EN_ROUTE, ARRIVED, or UNAVAILABLE states are filtered out automatically.
 *
 * SELECTION MECHANISM:
 * - For Phase 2, node distance is computed as |vehicle.location_node - incident.location_node|.
 * - The candidate unit with the smallest distance value is selected as the recommended unit.
 */

#include "vehicle.h"

VehicleList* vehicle_list_create(void) {
    VehicleList* list = (VehicleList*)malloc(sizeof(VehicleList));
    if (!list) {
        fprintf(stderr, "Error: Memory allocation failed for VehicleList.\n");
        return NULL;
    }
    list->head = NULL;
    list->count = 0;
    return list;
}

void vehicle_list_destroy(VehicleList* list) {
    if (!list) return;
    
    VehicleNode* current = list->head;
    while (current != NULL) {
        VehicleNode* temp = current;
        current = current->next;
        free(temp);
    }
    free(list);
}

bool vehicle_add(VehicleList* list, int id, const char* callsign, VehicleType type, 
                VehicleStatus status, int location_node) {
    if (!list) return false;

    VehicleNode* new_node = (VehicleNode*)malloc(sizeof(VehicleNode));
    if (!new_node) {
        fprintf(stderr, "Error: Memory allocation failed for VehicleNode.\n");
        return false;
    }

    new_node->data.id = id;
    strncpy(new_node->data.callsign, callsign, MAX_NAME_LEN - 1);
    new_node->data.callsign[MAX_NAME_LEN - 1] = '\0';
    new_node->data.type = type;
    new_node->data.status = status;
    new_node->data.location_node = location_node;
    new_node->data.assigned_incident_id = 0;

    /* Insert at the head of the Singly Linked List in O(1) time */
    new_node->next = list->head;
    list->head = new_node;
    list->count++;

    return true;
}

Vehicle* vehicle_find_by_id(VehicleList* list, int vehicle_id) {
    if (!list) return NULL;

    VehicleNode* current = list->head;
    while (current != NULL) {
        if (current->data.id == vehicle_id) {
            return &(current->data);
        }
        current = current->next;
    }
    return NULL;
}

bool vehicle_update_status(VehicleList* list, int vehicle_id, VehicleStatus new_status, int assigned_incident_id) {
    Vehicle* v = vehicle_find_by_id(list, vehicle_id);
    if (!v) return false;

    v->status = new_status;
    v->assigned_incident_id = assigned_incident_id;
    return true;
}

int vehicle_count_available(const VehicleList* list, VehicleType type) {
    if (!list) return 0;

    int available_count = 0;
    VehicleNode* current = list->head;
    while (current != NULL) {
        if (current->data.status == VEHICLE_AVAILABLE) {
            if ((int)type == -1 || current->data.type == type) {
                available_count++;
            }
        }
        current = current->next;
    }
    return available_count;
}

VehicleType get_required_vehicle_type(const char* emergency_type) {
    if (!emergency_type) return VEHICLE_AMBULANCE;

    if (strstr(emergency_type, "Cardiac") || strstr(emergency_type, "Medical") || strstr(emergency_type, "Accident")) {
        return VEHICLE_AMBULANCE;
    } else if (strstr(emergency_type, "Fire")) {
        return VEHICLE_FIRE_ENGINE;
    } else if (strstr(emergency_type, "Crime") || strstr(emergency_type, "Police") || strstr(emergency_type, "Robbery")) {
        return VEHICLE_POLICE;
    }

    /* Default fallback for unclassified emergency types: Ambulance */
    return VEHICLE_AMBULANCE;
}

Vehicle* vehicle_find_nearest_available(VehicleList* list, VehicleType type, int incident_node) {
    if (!list) return NULL;

    VehicleNode* current = list->head;
    Vehicle* nearest_vehicle = NULL;
    int min_distance = INF_DISTANCE;

    while (current != NULL) {
        /* Filter 1: Required Vehicle Type | Filter 2: Strictly AVAILABLE status */
        if (current->data.type == type && current->data.status == VEHICLE_AVAILABLE) {
            /* Phase 2 node distance metric: |vehicle_node - incident_node| */
            int dist = abs(current->data.location_node - incident_node);
            if (dist < min_distance) {
                min_distance = dist;
                nearest_vehicle = &(current->data);
            }
        }
        current = current->next;
    }

    return nearest_vehicle;
}

void vehicle_display_all(const VehicleList* list) {
    if (!list) return;

    printf("\n=========================================================================\n");
    printf(" EMERGENCY VEHICLE REGISTRY (Total Fleet Units: %d)\n", list->count);
    printf("=========================================================================\n");
    if (list->count == 0) {
        printf(" [No vehicles registered in list]\n");
    } else {
        printf(" %-8s | %-10s | %-15s | %-15s | %-8s | %-10s\n",
               "Unit ID", "Callsign", "Vehicle Type", "Status", "Node", "Incident ID");
        printf(" -------------------------------------------------------------------------\n");

        VehicleNode* current = list->head;
        while (current != NULL) {
            const char* type_str = "UNKNOWN";
            switch (current->data.type) {
                case VEHICLE_AMBULANCE:   type_str = "AMBULANCE"; break;
                case VEHICLE_FIRE_ENGINE: type_str = "FIRE ENGINE"; break;
                case VEHICLE_POLICE:      type_str = "POLICE"; break;
            }

            const char* status_str = "UNKNOWN";
            switch (current->data.status) {
                case VEHICLE_AVAILABLE:   status_str = "AVAILABLE"; break;
                case VEHICLE_DISPATCHED:  status_str = "DISPATCHED"; break;
                case VEHICLE_EN_ROUTE:    status_str = "EN ROUTE"; break;
                case VEHICLE_ARRIVED:     status_str = "ARRIVED"; break;
                case VEHICLE_UNAVAILABLE: status_str = "UNAVAILABLE"; break;
            }

            printf(" %-8d | %-10s | %-15s | %-15s | Node %-3d | %-10d\n",
                   current->data.id,
                   current->data.callsign,
                   type_str,
                   status_str,
                   current->data.location_node,
                   current->data.assigned_incident_id);
            current = current->next;
        }
    }
    printf("=========================================================================\n\n");
}
