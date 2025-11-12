#include "waste.h"
#include <stdlib.h>
#include <string.h>


static AdjNode* create_adj_node(int idx) {
    AdjNode *node = (AdjNode*) malloc(sizeof(AdjNode));
    if (!node) {
        fprintf(stderr, "Memory allocation failed for adjacency node.\n");
        exit(EXIT_FAILURE);
    }
    node->zone_index = idx;
    node->next = NULL;
    return node;
}

City* create_city(void) {
    City *city = (City*) malloc(sizeof(City));
    if (!city) {
        fprintf(stderr, "Memory allocation failed for City.\n");
        exit(EXIT_FAILURE);
    }
    city->zone_count = 0;
    city->next_request_id = 1;
    for (int i = 0; i < MAX_ZONES; i++) {
        city->zones[i].adj = NULL;
        city->zones[i].visited = 0;
        city->queues[i].front = city->queues[i].rear = NULL;
        city->queues[i].size = 0;
    }
    return city;
}

void destroy_city(City *city) {
    if (!city) return;
    for (int i = 0; i < city->zone_count; i++) {
        AdjNode *a = city->zones[i].adj;
        while (a) {
            AdjNode *tmp = a;
            a = a->next;
            free(tmp);
        }
        Pickup *p = city->queues[i].front;
        while (p) {
            Pickup *tmp = p;
            p = p->next;
            free(tmp);
        }
    }
    free(city);
}

int add_zone(City *city, const char *name) {
    if (!city || city->zone_count >= MAX_ZONES) {
        printf("Cannot add more zones.\n");
        return -1;
    }
    Zone *z = &city->zones[city->zone_count];
    strncpy(z->name, name, NAME_LEN - 1);
    z->name[NAME_LEN - 1] = '\0';
    z->adj = NULL;
    z->visited = 0;
    printf("Added zone '%s' with index %d.\n", name, city->zone_count);
    return city->zone_count++;
}

void add_connection(City *city, int a, int b) {
    if (!city || a < 0 || b < 0 || a >= city->zone_count || b >= city->zone_count) {
        printf("Invalid zone indices.\n");
        return;
    }
    AdjNode *n1 = create_adj_node(b);
    n1->next = city->zones[a].adj;
    city->zones[a].adj = n1;

    AdjNode *n2 = create_adj_node(a);
    n2->next = city->zones[b].adj;
    city->zones[b].adj = n2;

    printf("Connected '%s' <-> '%s'\n", city->zones[a].name, city->zones[b].name);
}

void register_pickup(City *city, int zone_idx, const char *details) {
    if (!city || zone_idx < 0 || zone_idx >= city->zone_count) {
        printf("Invalid zone index.\n");
        return;
    }
    Pickup *p = (Pickup*) malloc(sizeof(Pickup));
    if (!p) {
        fprintf(stderr, "Memory allocation failed for pickup.\n");
        exit(EXIT_FAILURE);
    }
    p->id = city->next_request_id++;
    strncpy(p->details, details, sizeof(p->details)-1);
    p->details[sizeof(p->details)-1] = '\0';
    p->next = NULL;

    PickupQueue *q = &city->queues[zone_idx];
    if (q->rear == NULL)
        q->front = q->rear = p;
    else {
        q->rear->next = p;
        q->rear = p;
    }
    q->size++;
    printf("Registered pickup #%d for '%s'.\n", p->id, city->zones[zone_idx].name);
}

void view_queue(const City *city, int zone_idx) {
    if (!city || zone_idx < 0 || zone_idx >= city->zone_count) {
        printf("Invalid zone.\n");
        return;
    }
    const PickupQueue *q = &city->queues[zone_idx];
    printf("Queue for '%s' (%d requests):\n", city->zones[zone_idx].name, q->size);
    if (!q->front) { printf("  (empty)\n"); return; }
    const Pickup *cur = q->front;
    while (cur) {
        printf("  #%d: %s\n", cur->id, cur->details);
        cur = cur->next;
    }
}

void collect_one_from_zone(City *city, int zone_idx) {
    if (!city) return;
    PickupQueue *q = &city->queues[zone_idx];
    if (!q->front) {
        printf("No requests in '%s'.\n", city->zones[zone_idx].name);
        return;
    }
    Pickup *p = q->front;
    q->front = p->next;
    if (!q->front) q->rear = NULL;
    q->size--;
    printf("Collected #%d from '%s' (%s)\n", p->id, city->zones[zone_idx].name, p->details);
    free(p);
}

void reset_visited(City *city) {
    for (int i = 0; i < city->zone_count; i++)
        city->zones[i].visited = 0;
}

void print_zones(const City *city) {
    printf("Zones (%d):\n", city->zone_count);
    for (int i = 0; i < city->zone_count; i++)
        printf("  %d: %s\n", i, city->zones[i].name);
}

void bfs(City *city, int start_idx, int simulate) {
    if (!city || start_idx < 0 || start_idx >= city->zone_count) return;

    int *queue = malloc(sizeof(int) * city->zone_count);
    if (!queue) { fprintf(stderr, "Memory allocation failed.\n"); return; }

    int front = 0, rear = 0;
    reset_visited(city);
    queue[rear++] = start_idx;
    city->zones[start_idx].visited = 1;

    printf("BFS: ");
    while (front < rear) {
        int cur = queue[front++];
        printf("%s ", city->zones[cur].name);
        if (simulate)
            while (city->queues[cur].size) collect_one_from_zone(city, cur);
        for (AdjNode *a = city->zones[cur].adj; a; a = a->next)
            if (!city->zones[a->zone_index].visited) {
                city->zones[a->zone_index].visited = 1;
                queue[rear++] = a->zone_index;
            }
    }
    printf("\n");
    free(queue);
}

static void dfs_visit(City *city, int idx, int simulate) {
    city->zones[idx].visited = 1;
    printf("%s ", city->zones[idx].name);
    if (simulate)
        while (city->queues[idx].size) collect_one_from_zone(city, idx);
    for (AdjNode *a = city->zones[idx].adj; a; a = a->next)
        if (!city->zones[a->zone_index].visited)
            dfs_visit(city, a->zone_index, simulate);
}

void dfs(City *city, int start_idx, int simulate) {
    if (!city || start_idx < 0 || start_idx >= city->zone_count) return;
    reset_visited(city);
    printf("DFS: ");
    dfs_visit(city, start_idx, simulate);
    printf("\n");
}
