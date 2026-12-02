prog: prog.o libtemperature.so
	gcc prog.o ./libtemperature.so -o prog

prog.o: prog.c ../00-library/temperature.h
	gcc -Wall -I../00-library -c prog.c -o prog.o

libtemperature.so: temperature.o
	gcc -shared temperature.o -o libtemperature.so

temperature.o: ../00-library/temperature.c ../00-library/temperature.h
	gcc -Wall -fPIC -c ../00-library/temperature.c -o temperature.o

clean:
	rm -f prog prog.o temperature.o libtemperature.so

.PHONY: clean
