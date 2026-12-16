CC = clang
CFLAGS = -Wall -Wextra -g
LIBS = -lsqlite3

all: reservation_system

reservation_system: main.o trip.o database.o
	$(CC) $(CFLAGS) main.o trip.o database.o -o reservation_system $(LIBS)

main.o: main.c trip.h database.h
	$(CC) $(CFLAGS) -c main.c

trip.o: trip.c trip.h
	$(CC) $(CFLAGS) -c trip.c

database.o: database.c database.h
	$(CC) $(CFLAGS) -c database.c

clean:
	rm -f *.o reservation_system sqlite_test
