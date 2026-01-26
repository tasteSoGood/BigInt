CC = gcc
CFLAGS = -Wall -g -O2
TARGET = main

all: $(TARGET)

main: main.c
	$(CC) $(CFLAGS) main.c -o $(TARGET)

clean:
	rm -f $(TARGET)
