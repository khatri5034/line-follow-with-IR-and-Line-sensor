# Makefile for CSC-615 Assignment 1: Follow the Line but Stop
# This Makefile compiles the program using the pigpio library and 
# the pthread library for the threads.

CFLAGS = -Wall -g

EXEC = followLine

OBJ = Thread_Logic.o main.o

$(EXEC): $(OBJ)
	$(CC) $(OBJ) -o $(EXEC) -lpigpio -lrt -lpthread 
	
%.o: %.c
	$(CC) -c $(CFLAGS) $< -o $@

clean:
	rm -f *.o $(EXEC)