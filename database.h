#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>

int initializeDatabase(const char *filename);
sqlite3 *getDatabase(void);
void closeDatabase(void);

#endif
