CC = gcc
CFLAGS = -std=c99-Wall-Wextra-pedantic

scanner: main.c scanner.c scanner.h
	$(CC) $(CFLAGS) -o scanner main.c scanner.c

test: scanner
 ./scanner sample.txt

clean: 
	rm -f scanner