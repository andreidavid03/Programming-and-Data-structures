CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = vehicle_registry
OBJS = main.o file.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c file.h
	$(CC) $(CFLAGS) -c main.c

file.o: file.c file.h
	$(CC) $(CFLAGS) -c file.c

clean:
	rm -f $(OBJS) $(TARGET) registry.dat

.PHONY: clean