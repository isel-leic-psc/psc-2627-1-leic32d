.PHONY: clean

ixprog: ixprog.o ixlist.o
	gcc -o ixprog ixprog.o ixlist.o

ixprog.o: ixprog.c ixlist.h
	gcc -std=c2x -c -Wall -Wextra -Wpedantic ixprog.c -o ixprog.o

ixlist.o: ixlist.c ixlist.h
	gcc -std=c2x -c -Wall -Wextra -Wpedantic ixlist.c -o ixlist.o

clean:
	rm -f ixprog ixprog.o ixlist.o
