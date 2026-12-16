#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "trip.h"

Trip* loadTrips(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) return NULL;

    Trip* head = NULL;
    int id, total;
    char type[20], origin[MAX_STR], dest[MAX_STR], date[20];

    while(fscanf(f, "%d;%19[^;];%1023[^;];%1023[^;];%19[^;];%d\n",
                 &id, type, origin, dest, date, &total) == 6) {

        Trip* t = malloc(sizeof(Trip));
        t->tripID = id;
        strcpy(t->type, type);
        strcpy(t->origin, origin);
        strcpy(t->destination, dest);
        strcpy(t->date, date);
        t->totalSeats = total;

        t->seats = malloc(sizeof(Seat) * total);
        for(int i=0; i<total; i++){
            t->seats[i].seatNumber = i+1;
            t->seats[i].isBooked = 0;
            strcpy(t->seats[i].customerName, "");
        }

        t->next = head;
        head = t;
    }

    fclose(f);
    return head;
}

void saveTrips(const char* filename, Trip* head) {
    FILE* f = fopen(filename, "w");
    if (!f) {
        printf("Error opening file for writing\n");
        return;
    }

    Trip* curr = head;
    while(curr) {
        fprintf(f, "%d;%s;%s;%s;%s;%d\n",
                curr->tripID, curr->type, curr->origin,
                curr->destination, curr->date, curr->totalSeats);
        curr = curr->next;
    }

    fclose(f);
}

Trip* addTrip(Trip* head) {
    Trip* t = malloc(sizeof(Trip));
    t->tripID = (head ? head->tripID + 1 : 1);

    printf("Enter trip type (Bus/Train/Air): ");
    scanf("%19s", t->type);
    printf("Enter origin: ");
    scanf("%1023s", t->origin);
    printf("Enter destination: ");
    scanf("%1023s", t->destination);
    printf("Enter date (YYYY-MM-DD): ");
    scanf("%19s", t->date);
    printf("Enter total seats: ");
    scanf("%d", &t->totalSeats);

    t->seats = malloc(sizeof(Seat) * t->totalSeats);
    for(int i=0; i<t->totalSeats; i++){
        t->seats[i].seatNumber = i+1;
        t->seats[i].isBooked = 0;
        strcpy(t->seats[i].customerName, "");
    }

    t->next = head;
    printf("Trip added with ID %d\n", t->tripID);
    return t;
}

void viewTrips(Trip* head) {
    if (!head) {
        printf("No trips available.\n");
        return;
    }

    Trip* curr = head;
    printf("\nID | Type  | Origin -> Destination | Date       | Seats\n");
    printf("---------------------------------------------------------\n");
    while(curr) {
        printf("%d  | %s | %s -> %s | %s | %d\n",
               curr->tripID, curr->type, curr->origin,
               curr->destination, curr->date, curr->totalSeats);
        curr = curr->next;
    }
}

void bookSeat(Trip* head) {
    if (!head) { printf("No trips to book.\n"); return; }

    int id, seatNum;
    char name[MAX_STR];
    printf("Enter Trip ID: ");
    scanf("%d", &id);

    Trip* t = head;
    while(t && t->tripID != id) t = t->next;
    if(!t) { printf("Trip not found.\n"); return; }

    printf("Enter seat number (1-%d): ", t->totalSeats);
    scanf("%d", &seatNum);
    if(seatNum < 1 || seatNum > t->totalSeats) { printf("Invalid seat number.\n"); return; }
    if(t->seats[seatNum-1].isBooked) { printf("Seat already booked.\n"); return; }

    printf("Enter customer name: ");
    scanf("%1023s", name);

    t->seats[seatNum-1].isBooked = 1;
    strcpy(t->seats[seatNum-1].customerName, name);

    printf("Seat %d booked successfully for %s.\n", seatNum, name);
}

void cancelSeat(Trip* head) {
    if (!head) { printf("No trips available.\n"); return; }

    int id, seatNum;
    printf("Enter Trip ID: ");
    scanf("%d", &id);

    Trip* t = head;
    while(t && t->tripID != id) t = t->next;
    if(!t) { printf("Trip not found.\n"); return; }

    printf("Enter seat number to cancel: ");
    scanf("%d", &seatNum);
    if(seatNum < 1 || seatNum > t->totalSeats) { printf("Invalid seat number.\n"); return; }
    if(!t->seats[seatNum-1].isBooked) { printf("Seat is not booked.\n"); return; }

    t->seats[seatNum-1].isBooked = 0;
    strcpy(t->seats[seatNum-1].customerName, "");
    printf("Seat %d canceled successfully.\n", seatNum);
}

void freeTrips(Trip* head) {
    while(head){
        Trip* tmp = head;
        head = head->next;
        free(tmp->seats);
        free(tmp);
    }
}
