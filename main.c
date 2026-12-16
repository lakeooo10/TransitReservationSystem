#include <stdio.h>
#include "trip.h"
#include "database.h"

int main(void) {
    if (!initializeDatabase("../data/transit.db")) {
        fprintf(stderr, "Could not initialize database.\n");
        return 1;
    }
    Trip* trips = loadTrips("../data/trips.txt");
    int choice;
    char input[100];
    char extra;

    while (1) {
        printf("\n=== Reservation System ===\n");
        printf("1. View Trips\n");
        printf("2. Add Trip\n");
        printf("3. Book Seat\n");
        printf("4. Cancel Reservation\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\nInput ended. Exiting...\n");
            break;
        }

        if (sscanf(input, "%d %c", &choice, &extra) != 1) {
            printf("Invalid input! Please enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                viewTrips(trips);
                break;
            case 2:
                trips = addTrip(trips);
                break;
            case 3:
                bookSeat(trips);
                break;
            case 4:
                cancelSeat(trips);
                break;
            case 0:
                saveTrips("../data/trips.txt", trips);
                freeTrips(trips);
                printf("Thank you for using the Reservation System!\n");
                   closeDatabase(); return 0;
            default:
                printf("Invalid option! Choose 0 through 4.\n");
        }
    }

    saveTrips("../data/trips.txt", trips);
    freeTrips(trips);
    return 0;
}
