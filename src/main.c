/**
 * @file main.c
 * @brief Interactive Menu-Driven Command System & Demonstration Harness.
 *
 * INTELLIGENT EMERGENCY RESPONSE & DISPATCH MANAGEMENT SYSTEM
 * Includes:
 * 1. Interactive CLI Menu for real-time incident reporting and priority queue inspection.
 * 2. Automated Phase 1-4 Verification Suite for full data structure evaluation.
 */

#include "incident.h"
#include "vehicle.h"
#include "graph.h"
#include "sort_search.h"

/* Helper function to clear input buffer */
static void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Prototype for automated demonstration suite */
static void run_automated_demonstrations(PriorityQueue* pq, VehicleList* vlist, Graph* city_map);

/* Helper function to handle interactive incident addition */
static void handle_add_incident(PriorityQueue* pq) {
    if (!pq) return;

    int id = 0, severity_choice = 0, people_affected = 0, location_node = 0;
    char emergency_type[MAX_NAME_LEN] = {0};

    printf("\n=========================================================================\n");
    printf(" ADD NEW EMERGENCY INCIDENT TO BINARY MAX-HEAP\n");
    printf("=========================================================================\n");

    printf(" Enter Incident ID (e.g., 106)      : ");
    if (scanf("%d", &id) != 1) {
        printf(" [!] Invalid input for Incident ID.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    printf(" Enter Emergency Type (e.g. Fire)   : ");
    if (fgets(emergency_type, sizeof(emergency_type), stdin) != NULL) {
        size_t len = strlen(emergency_type);
        if (len > 0 && emergency_type[len - 1] == '\n') {
            emergency_type[len - 1] = '\0';
        }
    }

    printf(" Select Severity Level:\n");
    printf("   1. LOW\n   2. MEDIUM\n   3. HIGH\n   4. CRITICAL\n");
    printf(" Choice (1-4)                       : ");
    if (scanf("%d", &severity_choice) != 1 || severity_choice < 1 || severity_choice > 4) {
        printf(" [!] Invalid severity choice. Defaulting to MEDIUM.\n");
        severity_choice = 2;
    }
    clear_input_buffer();

    IncidentPriority severity = (IncidentPriority)severity_choice;

    printf(" Enter Number of People Affected    : ");
    if (scanf("%d", &people_affected) != 1 || people_affected < 0) {
        people_affected = 0;
    }
    clear_input_buffer();

    printf(" Enter Location Node ID (0-8)       : ");
    if (scanf("%d", &location_node) != 1 || location_node < 0) {
        location_node = 0;
    }
    clear_input_buffer();

    /* Create incident using existing create_incident logic */
    Incident new_inc = create_incident(id, emergency_type, severity, people_affected, location_node);

    /* Insert into existing Binary Max-Heap */
    if (pq_insert(pq, new_inc)) {
        printf("\n [+] SUCCESS: Incident #%d ('%s') created with Priority Score %d.\n",
               new_inc.id, new_inc.emergency_type, new_inc.priority_score);
        printf(" [+] Inserted into Binary Max-Heap Priority Queue (Sift-Up rebalanced).\n");
    } else {
        printf(" [!] FAILED: Priority Queue insertion failed.\n");
    }
    printf("=========================================================================\n\n");
}

/* Helper function to handle interactive route calculation */
static void handle_find_shortest_route(const Graph* graph) {
    if (!graph) return;

    int src = 0, dest = 0;
    printf("\n=========================================================================\n");
    printf(" ROAD NETWORK ROUTE FINDER (DIJKSTRA'S ALGORITHM)\n");
    printf("=========================================================================\n");
    printf(" Enter Source Node ID (0-%d)     : ", graph->num_vertices - 1);
    if (scanf("%d", &src) != 1 || src < 0 || src >= graph->num_vertices) {
        printf(" [!] Invalid source node ID.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    printf(" Enter Destination Node ID (0-%d): ", graph->num_vertices - 1);
    if (scanf("%d", &dest) != 1 || dest < 0 || dest >= graph->num_vertices) {
        printf(" [!] Invalid destination node ID.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    int dist[128];
    int parent[128];
    dijkstra(graph, src, dist, parent);

    printf("\n-------------------------------------------------------------------------\n");
    print_shortest_path(src, dest, parent, dist);
    printf("-------------------------------------------------------------------------\n\n");
}

int main(void) {
    /* 1. Initialize Subsystem Data Structures */
    PriorityQueue* pq = pq_create(20);
    VehicleList* vlist = vehicle_list_create();
    Graph* city_map = graph_create(9);

    if (!pq || !vlist || !city_map) {
        fprintf(stderr, "Fatal Error: Failed to initialize subsystem data structures.\n");
        return EXIT_FAILURE;
    }

    /* Seed Default Fleet Vehicles */
    vehicle_add(vlist, 201, "A01", VEHICLE_AMBULANCE,   VEHICLE_AVAILABLE, 2);
    vehicle_add(vlist, 202, "A02", VEHICLE_AMBULANCE,   VEHICLE_AVAILABLE, 8);
    vehicle_add(vlist, 301, "F01", VEHICLE_FIRE_ENGINE, VEHICLE_AVAILABLE, 5);
    vehicle_add(vlist, 401, "P01", VEHICLE_POLICE,      VEHICLE_AVAILABLE, 1);

    /* Seed Default City Road Network */
    graph_add_edge(city_map, 0, 1, 4, true);
    graph_add_edge(city_map, 0, 2, 3, true);
    graph_add_edge(city_map, 0, 4, 5, true);
    graph_add_edge(city_map, 2, 3, 5, true);
    graph_add_edge(city_map, 2, 7, 12, true);
    graph_add_edge(city_map, 3, 7, 8, true);
    graph_add_edge(city_map, 2, 4, 2, true);
    graph_add_edge(city_map, 4, 5, 2, true);
    graph_add_edge(city_map, 5, 7, 2, true);
    graph_add_edge(city_map, 8, 3, 15, true);
    graph_add_edge(city_map, 8, 6, 3, true);
    graph_add_edge(city_map, 6, 1, 2, true);
    graph_add_edge(city_map, 1, 3, 2, true);

    /* Seed Initial Incidents into Max-Heap Priority Queue */
    pq_insert(pq, create_incident(101, "Cardiac Emergency",   PRIORITY_CRITICAL, 1, 7));
    pq_insert(pq, create_incident(102, "Building Fire",       PRIORITY_HIGH,     5, 3));
    pq_insert(pq, create_incident(103, "Minor Road Accident", PRIORITY_MEDIUM,   2, 1));

    int choice = 0;
    while (1) {
        printf("=========================================================================\n");
        printf(" INTELLIGENT EMERGENCY RESPONSE & DISPATCH MANAGEMENT SYSTEM\n");
        printf("=========================================================================\n");
        printf(" 1. Add New Emergency Incident (Insert into Max-Heap)\n");
        printf(" 2. Display Current Priority Queue (Max-Heap Status)\n");
        printf(" 3. Extract & Process Highest Priority Incident (Sift-Down)\n");
        printf(" 4. View Vehicle Fleet Registry & Match Nearest Unit\n");
        printf(" 5. View City Road Network & Compute Dijkstra Shortest Route\n");
        printf(" 6. Run Array Bubble Sort & Linear Search Demonstration\n");
        printf(" 7. Run Full Automated Phase 1-4 Test Suite\n");
        printf(" 8. Exit System\n");
        printf("=========================================================================\n");
        printf(" Enter Option (1-8): ");

        if (scanf("%d", &choice) != 1) {
            printf(" [!] Invalid input. Please enter a number between 1 and 8.\n\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1:
                handle_add_incident(pq);
                break;

            case 2:
                pq_print(pq);
                break;

            case 3: {
                Incident ext;
                if (pq_extract_max(pq, &ext)) {
                    printf("\n=========================================================================\n");
                    printf(" EXTRACTED HIGHEST PRIORITY EMERGENCY (Sift-Down Complete)\n");
                    printf("=========================================================================\n");
                    printf("  Incident ID    : %d\n", ext.id);
                    printf("  Emergency Type : %s\n", ext.emergency_type);
                    printf("  Priority Score : %d\n", ext.priority_score);
                    printf("  Location Node  : Node %d\n", ext.location_node);
                    printf("=========================================================================\n");
                    pq_print(pq);
                } else {
                    printf("\n [!] Priority Queue is currently empty.\n\n");
                }
                break;
            }

            case 4: {
                vehicle_display_all(vlist);
                printf(" Match Unit Test: Searching nearest Ambulance for Node 7...\n");
                Vehicle* match = vehicle_find_nearest_available(vlist, VEHICLE_AMBULANCE, 7);
                if (match) {
                    printf(" [+] Recommended Available Unit: %s (ID: %d) at Node %d\n\n",
                           match->callsign, match->id, match->location_node);
                }
                break;
            }

            case 5:
                graph_print(city_map);
                handle_find_shortest_route(city_map);
                break;

            case 6: {
                printf("\n--- RUNNING BUBBLE SORT & LINEAR SEARCH DEMO ---\n");
                Incident demo_arr[5];
                demo_arr[0] = create_incident(103, "Minor Road Accident", PRIORITY_MEDIUM,   2, 1);
                demo_arr[1] = create_incident(101, "Cardiac Emergency",   PRIORITY_CRITICAL, 1, 7);
                demo_arr[2] = create_incident(105, "Robbery in Progress", PRIORITY_HIGH,     2, 4);
                demo_arr[3] = create_incident(104, "Water Pipe Burst",    PRIORITY_MEDIUM,   2, 5);
                demo_arr[4] = create_incident(102, "Building Fire",       PRIORITY_HIGH,     5, 3);

                print_incident_array(demo_arr, 5, "BEFORE BUBBLE SORT (UNSORTED ARRAY)");
                bubble_sort_incidents(demo_arr, 5);
                print_incident_array(demo_arr, 5, "AFTER BUBBLE SORT (SORTED BY PRIORITY SCORE)");

                int search_idx = linear_search_incident(demo_arr, 5, 102);
                printf("[*] Linear Search for Incident #102: ");
                if (search_idx != -1) {
                    printf("FOUND at index [%d] (%s, Score: %d)\n\n",
                           search_idx, demo_arr[search_idx].emergency_type, demo_arr[search_idx].priority_score);
                } else {
                    printf("NOT FOUND\n\n");
                }
                break;
            }

            case 7:
                run_automated_demonstrations(pq, vlist, city_map);
                break;

            case 8:
                printf("\n[+] Cleaning up all allocated dynamic memory...\n");
                pq_destroy(pq);
                vehicle_list_destroy(vlist);
                graph_destroy(city_map);
                printf("[+] System shut down cleanly. Exiting program.\n");
                return EXIT_SUCCESS;

            default:
                printf(" [!] Invalid option. Please select between 1 and 8.\n\n");
                break;
        }
    }

    return EXIT_SUCCESS;
}

/* Automated test harness keeping all Phase 1-4 demonstrations preserved */
static void run_automated_demonstrations(PriorityQueue* pq, VehicleList* vlist, Graph* city_map) {
    (void)pq;
    (void)vlist;
    (void)city_map;

    printf("\n=========================================================================\n");
    printf(" AUTOMATED PHASE 1-4 SYSTEM DEMONSTRATION SUITE\n");
    printf("=========================================================================\n");

    /* Phase 1 & 2 Verification */
    PriorityQueue* test_pq = pq_create(10);
    pq_insert(test_pq, create_incident(101, "Cardiac Emergency", PRIORITY_CRITICAL, 1, 7));
    pq_insert(test_pq, create_incident(102, "Building Fire",     PRIORITY_HIGH,     5, 3));
    pq_print(test_pq);

    /* Phase 3 Verification */
    int dist[9], parent[9];
    dijkstra(city_map, 2, dist, parent);
    print_shortest_path(2, 7, parent, dist);

    /* Phase 4 Verification */
    Incident demo[5];
    demo[0] = create_incident(103, "Minor Road Accident", PRIORITY_MEDIUM, 2, 1);
    demo[1] = create_incident(101, "Cardiac Emergency",   PRIORITY_CRITICAL, 1, 7);
    demo[2] = create_incident(105, "Robbery in Progress", PRIORITY_HIGH, 2, 4);
    demo[3] = create_incident(104, "Water Pipe Burst",    PRIORITY_MEDIUM, 2, 5);
    demo[4] = create_incident(102, "Building Fire",       PRIORITY_HIGH, 5, 3);

    bubble_sort_incidents(demo, 5);
    print_incident_array(demo, 5, "AUTOMATED BUBBLE SORT RESULTS");

    pq_destroy(test_pq);
    printf("=========================================================================\n");
    printf(" AUTOMATED SUITE COMPLETE\n");
    printf("=========================================================================\n\n");
}
