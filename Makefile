CC = gcc
CFLAGS = -Wall -Wextra

all : myAO

myAO : test.o myAO.o utility.o
	$(CC) -o $@ $(CFLAGS) $^

test.o : test.c myAO.h utility.h
	$(CC) -c $(CFLAGS) $^ 

myAO.o : myAO.c myAO.h
	$(CC) -c $(CFLAGS) $^ 

utility.o : utility.c utility.h
	$(CC) -c $(CFLAGS) $^

clean:
	rm myAO *.o *.gch