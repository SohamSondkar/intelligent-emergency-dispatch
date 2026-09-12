/**
 * @file common.h
 * @brief Common types, enums, and system-wide constants for the Intelligent Emergency Response & Dispatch Management System.
 */

#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define MAX_NAME_LEN 64
#define MAX_DESC_LEN 128
#define INF_DISTANCE 999999

/**
 * @brief Priority levels for reported incidents.
 */
typedef enum {
    PRIORITY_LOW = 1,
    PRIORITY_MEDIUM = 2,
    PRIORITY_HIGH = 3,
    PRIORITY_CRITICAL = 4
} IncidentPriority;

/**
 * @brief Lifecycle status of an emergency incident.
 */
typedef enum {
    STATUS_PENDING,
    STATUS_DISPATCHED,
    STATUS_IN_PROGRESS,
    STATUS_RESOLVED,
    STATUS_CANCELLED
} IncidentStatus;

/**
 * @brief Categorization of emergency vehicles.
 */
typedef enum {
    VEHICLE_AMBULANCE,
    VEHICLE_FIRE_ENGINE,
    VEHICLE_POLICE
} VehicleType;

/**
 * @brief Operational availability status of a vehicle.
 */
typedef enum {
    VEHICLE_AVAILABLE,
    VEHICLE_DISPATCHED,
    VEHICLE_EN_ROUTE,
    VEHICLE_ARRIVED,
    VEHICLE_UNAVAILABLE
} VehicleStatus;

#endif /* COMMON_H */
