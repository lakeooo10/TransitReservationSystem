# Capstone_project


# Air/Train/Bus Reservation System

A C-based command-line application for managing bus, train, and airplane reservations.

---

## 1. Problem Statement

The purpose of this project is to develop a reservation system that allows users to manage transportation trips for buses, trains, and airplanes. Users can add trips, view available trips, book seats, and cancel reservations through a simple menu-driven interface.

The program uses file handling to store trip information in `data/trips.txt`, allowing trip records to be loaded when the application starts.

## 2. Design and Architecture Details

### Data Structures

- **Trip Structure:** Contains the trip ID, transportation type, origin, destination, travel date, total number of seats, and a pointer to seats.
- **Seat Structure:** Contains the seat number, booking status, and customer name.
- **Linked List:** Uses a linked list of Trip structures to organize and manage multiple trips dynamically.

### File I/O

- Trip information is saved to and loaded from `data/trips.txt`.
- The current implementation saves trip details but does not restore previous seat bookings.

### Database Integration

- SQLite is included in the project.
- The database module initializes the database and creates tables for trips, passengers, and reservations.
- The current trip and reservation functions primarily use text-file storage rather than SQLite.

### Functions Implemented

| Function | Description |
|---|---|
| `addTrip()` | Adds a new trip. |
| `viewTrips()` | Displays available trips. |
| `bookSeat()` | Books a seat. |
| `cancelSeat()` | Cancels a seat reservation. |
| `saveTrips()` | Saves trip information. |
| `loadTrips()` | Loads trip information. |
| `freeTrips()` | Releases dynamically allocated memory. |

### User Interface

The application uses a menu-driven command-line interface that allows users to navigate through the available reservation options.

## 3. Pros and Cons of the Solution

### Pros

- Allows users to add and view trips.
- Supports booking and canceling seats.
- Uses file handling to store trip information.
- Uses linked lists and dynamic memory allocation.
- Includes an SQLite database initialization module.
- Provides a simple and easy-to-use command-line interface.

### Cons

- Operates through the command line rather than a graphical interface.
- Previous seat reservations are not restored when trips are loaded.
- SQLite is not fully integrated into trip and reservation operations.
- Input validation and error checking are limited.
- Does not support multiple users operating simultaneously.
- Does not include a customer-name-based reservation search.

## 4. Demo Video

The video below demonstrates the Air/Train/Bus Reservation System, including its project structure, compilation, and program functionality.

**[▶ Watch the Project Demonstration on UMN MediaSpace](https://mediaspace.umn.edu/media/t/1_jscgf9w2)**

---

**Project:** Air/Train/Bus Reservation System  
**Language:** C  
**Database:** SQLite  
**Interface:** Command-Line Interface (CLI)
