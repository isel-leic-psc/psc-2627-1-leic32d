# Load-time dynamic linking

This example uses the same program and library source as the static linking
example. Only the build process changes.

## Build and run

```sh
make
./prog
```

Read the Makefile and identify the four steps:

1. `gcc -fPIC -c` compiles the library into position-independent object code.
2. `gcc -shared` creates the shared library `libtemperature.so`.
3. `gcc -c` compiles the program source into `prog.o`.
4. `gcc` links `prog.o` with the shared library. The executable records a
   dependency on the library instead of incorporating its code.

The dynamic linker loads the library when the program starts, before `main`
is called. Function addresses may be resolved later, on their first call.

## Inspect the files

```sh
nm -D libtemperature.so
nm -D prog
ldd ./prog
readelf -d prog
```

- `nm -D` displays dynamic symbols. Both conversion functions are defined
  (`T`) in the library but undefined (`U`) in the executable.
- `ldd` lists `./libtemperature.so` among the program's dependencies.
- `readelf -d` shows a `NEEDED` entry for `./libtemperature.so`.

## Experiments

Rename the shared library and try to run the program:

```sh
mv libtemperature.so libtemperature.so.bak
./prog
mv libtemperature.so.bak libtemperature.so
```

Does the program reach `main`? Who reports the error?

Now try to run the executable from its parent directory:

```sh
cd ..
./02-load-time/prog
cd 02-load-time
./prog
```

The recorded library path is relative to the process's current working
directory, not to the location of the executable. The first execution fails;
the second succeeds.

Use `make clean` to remove the generated files.
