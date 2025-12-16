CC=g++
CFLAGS=-I. -Wall -Wextra -Werror
DEBUG=-g

main.o: main.cpp
	$(CC) -o main.o main.cpp $(CFLAGS)

clean:
	\rm *.o #*~ program
