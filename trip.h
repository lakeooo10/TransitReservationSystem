#ifndef TRIP_H
#define TRIP_H

#define MAX_STR 1024

typedef struct Seat {
    int seatNumber;
    int isBooked;
    char customerName[MAX_STR];
} Seat;

typedef struct Trip {
    int tripID;
    char type[20];
    char origin[MAX_STR];
    char destination[MAX_STR];
    char date[20];
    int totalSeats;
    Seat *seats;
    struct Trip *next;
} Trip;

Trip* loadTrips(const char* filename);
void saveTrips(const char* filename, Trip* head);
Trip* addTrip(Trip* head);
void viewTrips(Trip* head);
void bookSeat(Trip* head);
void cancelSeat(Trip* head);
void freeTrips(Trip* head);

#endif
