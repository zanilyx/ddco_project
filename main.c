#include "waste.h"
#include <stdlib.h>
#include <string.h>

int main() {
    City *city = create_city();
    int choice;

    printf("Smart City Waste Collection Route Planner\n");

    while (1) {
        printf("\nMenu:\n"
               "1. Add Zone\n"
               "2. Add Connection\n"
               "3. Register Pickup\n"
               "4. View Queue\n"
               "5. BFS Route\n"
               "6. DFS Route\n"
               "0. Exit\n"
               "Enter choice: ");

        if (scanf("%d", &choice) != 1) { while (getchar() != '\n'); continue; }

        if (choice == 0) break;

        switch (choice) {
            case 1: {
                char name[NAME_LEN];
                printf("Enter zone name: ");
                getchar();
                fgets(name, NAME_LEN, stdin);
                name[strcspn(name, "\n")] = '\0';
                add_zone(city, name);
                break;
            }
            case 2: {
                print_zones(city);
                int a, b;
                printf("Enter two zone indices: ");
                scanf("%d %d", &a, &b);
                add_connection(city, a, b);
                break;
            }
            case 3: {
                print_zones(city);
                int idx; char details[128];
                printf("Enter zone index: ");
                scanf("%d", &idx);
                printf("Enter pickup details: ");
                getchar();
                fgets(details, sizeof(details), stdin);
                details[strcspn(details, "\n")] = '\0';
                register_pickup(city, idx, details);
                break;
            }
            case 4: {
                print_zones(city);
                int idx;
                printf("Enter zone index: ");
                scanf("%d", &idx);
                view_queue(city, idx);
                break;
            }
            case 5:
            case 6: {
                print_zones(city);
                int idx;
                printf("Enter start zone index: ");
                scanf("%d", &idx);
                char c; int simulate = 0;
                printf("Simulate collection (y/n): ");
                scanf(" %c", &c);
                if (c == 'y' || c == 'Y') simulate = 1;
                if (choice == 5) bfs(city, idx, simulate);
                else dfs(city, idx, simulate);
                break;
            }
        }
    }

    destroy_city(city);
    printf("Exiting program...\n");
    return 0;
}
