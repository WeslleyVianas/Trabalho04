CC = gcc
CFLAGS = -Wall -Wextra -std=c11

programa: main.o binary_tree.o
	$(CC) $(CFLAGS) -o programa main.o binary_tree.o

main.o: main.c binary_tree.h
	$(CC) $(CFLAGS) -c main.c

binary_tree.o: binary_tree.c binary_tree.h
	$(CC) $(CFLAGS) -c binary_tree.c

clean:
	rm -f *.o programa
