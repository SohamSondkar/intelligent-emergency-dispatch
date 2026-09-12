/**
 * @file vehicle.h
 * @brief Vehicle representation and Singly Linked List registry interface for Phase 2.
 */

#ifndef VEHICLE_H
#define VEHICLE_H

#include "common.h"

/**
 * @brief Represents an emergency vehicle unit.
 */
typedef struct {
    int id;                             /* Unique Vehicle ID */
    char callsign[MAX_NAME_LEN];        /* Callsign name (e.g., "A01", "F01", "P01") */
    VehicleType type;                   /* Vehicle type (AMBULANCE, FIRE_ENGINE, POLICE) */
    VehicleStatus status;               /* Status (AVAILABLE, DISPATCHED, EN_ROUTE, ARRIVED, UNAVAILABLE) */
    int location_node;                  /* Current intersection/node location */
    int assigned_incident_id;           /* ID of assigned incident (0 if unassigned) */
} Vehicle;

/**
 * @brief Node for the Vehicle Singly Linked List.
 */
typedef struct VehicleNode {
    Vehicle data;
    struct VehicleNode* next;
} VehicleNode;

/**
 * @brief Singly Linked List registry for dynamic vehicle management.
 *
 * DATA STRUCTURE: Singly Linked List
 * Why appropriate:
 * 1. Emergency vehicle fleets expand and shrink dynamically (new acquisitions, decommissioned units).
 * 2. Provides O(1) dynamic memory insertion without needing pre-allocated array limits or reallocations.
 * 3. Simple sequential traversal for filtering available units.
 */
typedef struct {
    VehicleNode* head;
    int count;
} VehicleList;

/* Function Declarations */

/**
 * @brief Initializes an empty dynamic vehicle list.
 */
VehicleList* vehicle_list_create(void);

/**
 * @brief Safely frees the vehicle list and all dynamic nodes.
 */
void vehicle_list_destroy(VehicleList* list);

/**
 * @brief Adds a new vehicle to the linked list.
 */
bool vehicle_add(VehicleList* list, int id, const char* callsign, VehicleType type, 
                VehicleStatus status, int location_node);

/**
 * @brief Displays all vehicles in the linked list registry.
 */
void vehicle_display_all(const VehicleList* list);

/**
 * @brief Searches for a vehicle in the linked list by ID.
 * @return Pointer to Vehicle struct inside the node, or NULL if not found.
 */
Vehicle* vehicle_find_by_id(VehicleList* list, int vehicle_id);

/**
 * @brief Updates the status and assigned incident ID of a specific vehicle.
 */
bool vehicle_update_status(VehicleList* list, int vehicle_id, VehicleStatus new_status, int assigned_incident_id);

/**
 * @brief Counts available vehicles of a specific type (or all types if type parameter is -1).
 */
int vehicle_count_available(const VehicleList* list, VehicleType type);

/**
 * @brief Determines required vehicle type based on emergency description.
 * Mapping rules:
 * - Cardiac Emergency / Medical -> VEHICLE_AMBULANCE
 * - Building Fire / Fire         -> VEHICLE_FIRE_ENGINE
 * - Crime / Police Request      -> VEHICLE_POLICE
 * - Minor Road Accident          -> VEHICLE_AMBULANCE
 * - Other / Default              -> VEHICLE_AMBULANCE (documented default)
 */
VehicleType get_required_vehicle_type(const char* emergency_type);

/**
 * @brief Finds the nearest AVAILABLE vehicle matching the required vehicle type.
 *
 * FILTERING ALGORITHM:
 * Iterates through the Singly Linked List and considers ONLY nodes where:
 * 1. vehicle.type == required_type
 * 2. vehicle.status == VEHICLE_AVAILABLE
 *
 * NEAREST MATCHING ALGORITHM (Phase 2 simulated distance):
 * Uses node difference |vehicle.location_node - incident_node| to find minimum distance unit.
 * (Full graph shortest path routing via Dijkstra will be plugged in for Phase 3).
 */
Vehicle* vehicle_find_nearest_available(VehicleList* list, VehicleType type, int incident_node);

#endif /* VEHICLE_H */
