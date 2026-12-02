# Static linking

The library in `../00-library` provides two temperature conversion functions.
The program in `prog.c` uses these functions through `temperature.h`.

## Build and run

```sh
make
./prog
```

Read the Makefile and identify the four steps:

1. `gcc -c` compiles the library source into `temperature.o`.
2. `ar rcs` creates the static library `libtemperature.a` from the object file.
3. `gcc -c` compiles the program source into `prog.o`.
4. `gcc` links `prog.o` with the static library. The linker includes the
   required library code in the executable.

## Inspect the files

```sh
ar t libtemperature.a
nm libtemperature.a
nm prog.o
nm prog
ldd ./prog
readelf -d prog
```

- `ar t` lists the object files in the static library.
- `nm` shows both conversion functions as undefined symbols (`U`) in
  `prog.o`, but as defined code symbols (`T`) in the library and in the
  executable.
- `ldd` lists the shared libraries required by the executable. The C library
  is among them, but `libtemperature` is not.
- `readelf -d` shows the ELF dynamic section. There is no `NEEDED` entry for
  `libtemperature`.

Only our temperature library is linked statically; the executable still
uses the C library dynamically.

## Experiment

Remove the static library and run the program again:

```sh
rm libtemperature.a
./prog
```

Does the program still work? Why is the library file no longer needed?

Run `make` to restore the library. Use `make clean` to remove the generated
files.
