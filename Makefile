CC = gcc
CFLAGS = -Wall -Iinclude
TARGET = cpu_scheduler_simulator

SOURCES = src/cpu_scheduler_simulator.c src/scheduler.c src/queue.c
OBJECTS = $(SOURCES:.c=.o)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)
