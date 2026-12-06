CFLAGS = -std=c11 -Wall -Wextra -O2 -I../include 

all: ../cheap8

../cheap8: ../build/cheap8.o
	$(CC) $(CFLAGS) -o $@ $^

../build/cheap8.o: ./cheap8.c ../include/cheap8.h
	$(CC) $(CFLAGS) -o $@ -c $<

clean:
	@rm -f ../build/*.o

.PHONY: all debug test clean