# Makefile for Big Integer Calculation System
# Date: 2026-01-31

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
TARGET = bigint_demo
OBJS = main.o bigint.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c bigint.h
	$(CC) $(CFLAGS) -c main.c

bigint.o: bigint.c bigint.h
	$(CC) $(CFLAGS) -c bigint.c

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run

