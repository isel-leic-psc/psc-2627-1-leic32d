CC = gcc
CFLAGS = -std=c2x -Wall -Wextra -Wpedantic -g

.PHONY: all run clean

all: bin/geom bin/libgrect.so

bin/geom: obj/geom.o | bin
	$(CC) -o $@ $^ -ldl

bin/libgrect.so: obj/grect.o | bin
	$(CC) -shared -o $@ $^

obj/geom.o: src/geom.c | obj
	$(CC) $(CFLAGS) -c -o $@ $<

obj/grect.o: src/grect.c | obj
	$(CC) $(CFLAGS) -fPIC -c -o $@ $<

bin obj:
	mkdir -p $@

run: all
	GEOMLIBS=bin bin/geom < examples/figures.txt

clean:
	rm -f obj/*.o bin/geom bin/libgrect.so
