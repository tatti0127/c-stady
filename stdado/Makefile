CC = gcc
CFLAGS = -Wall -Wextra -std=c11

student : main.o student.o file.o
	$(CC) $(CFLAGS) -o student main.o student.o file.o

main.o : main.c student.h file.h
	$(CC) $(CFLAGS) -c main.c

student.o : student.c student.h
	$(CC) $(CFLAGS) -c student.c

file.o : file.c file.h student.h
	$(CC) $(CFLAGS) -c file.c

clean:
	rm -f *.o student
