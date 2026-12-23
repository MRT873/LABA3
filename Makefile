CC = gcc
CFLAGS = -Wall -Wextra -std=c11
COMMON = vector.c record.c sort.c io.c
HEADERS = vector.h record.h sort.h io.h cli.h

.PHONY: all test clean

all: laba3.exe test.exe bench.exe

laba3.exe: main.c cli.c $(COMMON) $(HEADERS)
	$(CC) $(CFLAGS) main.c cli.c $(COMMON) -o laba3.exe

test.exe: test.c cli.c $(COMMON) $(HEADERS)
	$(CC) $(CFLAGS) test.c cli.c $(COMMON) -o test.exe

bench.exe: bench.c $(COMMON) $(HEADERS)
	$(CC) $(CFLAGS) bench.c $(COMMON) -o bench.exe

test: test.exe
	./test.exe

clean:
	-cmd /C "del /Q laba3.exe test.exe bench.exe"