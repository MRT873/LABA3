CC = gcc
CFLAGS = -Wall -Wextra -std=c11
COMMON = vector.c record.c sort.c io.c

all: laba3.exe test.exe bench.exe

laba3.exe: main.c cli.c $(COMMON)
	$(CC) $(CFLAGS) main.c cli.c $(COMMON) -o laba3.exe

test.exe: test.c $(COMMON)
	$(CC) $(CFLAGS) test.c $(COMMON) -o test.exe

bench.exe: bench.c $(COMMON)
	$(CC) $(CFLAGS) bench.c $(COMMON) -o bench.exe

clean:
	-del /Q laba3.exe test.exe bench.exe