# Air/Train/Bus Reservation System

## Problem Statement
This program implements a reservation system for buses, trains, and airplanes. Users can add trips, view trips, book seats, and cancel reservations. All data is persistent in a text file, so trips and bookings remain after closing the program.

## Design and Architecture Details
- **Data Structures**:
  - `Trip` struct contains tripID, type, origin, destination, date, totalSeats, and a pointer to seats.
  - `Seat` struct contains seatNumber, isBooked, and customerName.
  - Linked list of `Trip` structs to store all trips.
- **File I/O**:
  - Trips are saved to and loaded from `data/trips.txt`.
- **Functions Implemented**:
  - `addTrip()`, `viewTrips()`, `bookSeat()`, `cancelSeat()`, `saveTrips()`, `loadTrips()`, `freeTrips()`.
- **Menu-driven CLI**:
  - Users navigate through options to manage trips and reservations.

## Pros and Cons of the Solution
**Pros**:
- Fully functional CRUD operations.
- Persistent storage.
- Dynamic memory management using linked lists.
- Simple and easy to understand CLI interface.

**Cons**:
- Only works from the command line (no GUI).
- Limited error checking (e.g., date format is simple).
- No concurrency support for multiple users.
- Seats cannot be automatically searched by customer name.

## Demo Video Link
https://mediaspace.umn.edu/media/t/1_jscgf9w2 


## How to Run
1. Navigate to `src` folder:
   ```bash
   cd src
# Capstone_project
