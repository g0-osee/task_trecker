CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
TARGET = task_tracker
SOURCES = main.c storage.c calendar.c stats.c
OBJECTS = $(SOURCES:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $(OBJECTS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET) tasks.dat

rebuild: clean all

run: $(TARGET)
	./$(TARGET)

help:
	@echo "Available commands:"
	@echo "  make       - build project"
	@echo "  make clean - clean project"
	@echo "  make run   - build and run"
	@echo "  make rebuild - rebuild from scratch"

.PHONY: all clean rebuild run help