CC = gcc
CFLAGS = -Wall -Wextra
TARGET = bin/ccret
SRC = ccret.c

build:
	mkdir -p bin
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -rf bin