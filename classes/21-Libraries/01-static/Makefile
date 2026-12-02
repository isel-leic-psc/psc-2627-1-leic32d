prog: prog.o libtemperature.a
	gcc prog.o ./libtemperature.a -o prog

prog.o: prog.c ../00-library/temperature.h
	gcc -Wall -I../00-library -c prog.c -o prog.o

libtemperature.a: temperature.o
	ar rcs libtemperature.a temperature.o

temperature.o: ../00-library/temperature.c ../00-library/temperature.h
	gcc -Wall -c ../00-library/temperature.c -o temperature.o

clean:
	rm -f prog prog.o temperature.o libtemperature.a

.PHONY: clean
