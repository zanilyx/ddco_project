#ifndef WASTE_H
#define WASTE_H

#include <stdio.h>

// --- Constants ---
#define MAX_ZONES 100
#define NAME_LEN 32

// --- Data Structures ---

typedef struct AdjNode {
    int zone_index;
    struct AdjNode *next;
} AdjNode;

typedef struct Zone {
    char name[NAME_LEN];
    AdjNode *adj;
    int visited;
} Zone;

typedef struct Pickup {
    int id;
    char details[128];
    struct Pickup *next;
} Pickup;

typedef struct PickupQueue {
    Pickup *front;
    Pickup *rear;
    int size;
} PickupQueue;

typedef struct City {
    Zone zones[MAX_ZONES];
    PickupQueue queues[MAX_ZONES];
    int zone_count;
    int next_request_id;
} City;

// --- Function Declarations ---
City* create_city(void);
void destroy_city(City *city);

int add_zone(City *city, const char *name);
void add_connection(City *city, int a, int b);
void register_pickup(City *city, int zone_idx, const char *details);
void view_queue(const City *city, int zone_idx);
void collect_one_from_zone(City *city, int zone_idx);
void bfs(City *city, int start_idx, int simulate_collection);
void dfs(City *city, int start_idx, int simulate_collection);
void print_zones(const City *city);
void reset_visited(City *city);

#endif
