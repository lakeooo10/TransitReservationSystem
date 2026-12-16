#include <stdio.h>
#include "database.h"

static sqlite3 *db = NULL;

int initializeDatabase(const char *filename) {
    int result = sqlite3_open(filename, &db);

    if (result != SQLITE_OK) {
        fprintf(stderr, "Database error: %s\n", sqlite3_errmsg(db));
        return 0;
    }

    const char *sql =
        "PRAGMA foreign_keys = ON;"

        "CREATE TABLE IF NOT EXISTS trips ("
        "trip_id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "type TEXT NOT NULL,"
        "origin TEXT NOT NULL,"
        "destination TEXT NOT NULL,"
        "travel_date TEXT NOT NULL,"
        "total_seats INTEGER NOT NULL CHECK(total_seats > 0)"
        ");"

        "CREATE TABLE IF NOT EXISTS passengers ("
        "passenger_id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "full_name TEXT NOT NULL"
        ");"

        "CREATE TABLE IF NOT EXISTS reservations ("
        "reservation_id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "trip_id INTEGER NOT NULL,"
        "passenger_id INTEGER NOT NULL,"
        "seat_number INTEGER NOT NULL,"
        "FOREIGN KEY (trip_id) REFERENCES trips(trip_id),"
        "FOREIGN KEY (passenger_id) REFERENCES passengers(passenger_id),"
        "UNIQUE (trip_id, seat_number)"
        ");";

    char *errorMessage = NULL;

    result = sqlite3_exec(db, sql, NULL, NULL, &errorMessage);

    if (result != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errorMessage);
        sqlite3_free(errorMessage);
        return 0;
    }

    printf("Database initialized successfully.\n");
    return 1;
}
sqlite3 *getDatabase(void) {
    return db;
}
void closeDatabase(void) {
    if (db != NULL) {
        sqlite3_close(db);
        db = NULL;
    }
}
