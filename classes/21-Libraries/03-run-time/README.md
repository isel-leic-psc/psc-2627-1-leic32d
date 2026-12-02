# Run-time dynamic linking

The shared library is built exactly as in the load-time linking example.
However, the program is now linked without `libtemperature.so`. Instead,
it explicitly loads the library and obtains the addresses of its functions
while running.

## Build and run

```sh
make
./prog
```

Read the Makefile: `gcc -c` compiles `prog.c` into `prog.o`, and a separate
`gcc` command links `prog.o` into the executable. The shared library is not
a dependency of the `prog` target.

Read `prog.c` and identify the operations:

- `dlopen` loads the shared library and returns a handle. `RTLD_NOW` requests
  immediate resolution of its undefined symbols.
- `dlsym` obtains the address of a function by name. The program stores each
  address in a function pointer and calls the function through that pointer.
- `dlclose` releases the library handle.
- `dlerror` provides a diagnostic when a dynamic loading operation fails.

## Inspect the files

```sh
nm -D libtemperature.so
nm -D prog
ldd ./prog
readelf -d prog
```

- `nm -D` shows the conversion functions in the library (`T`), but neither
  function appears in the executable's dynamic symbol table. Instead, the
  executable refers to `dlopen`, `dlsym`, `dlclose` and `dlerror`.
- `ldd` does not list `libtemperature.so`.
- `readelf -d` shows no `NEEDED` entry for `libtemperature.so`.

On Ubuntu 24.04, the dynamic loading functions are provided by the C library,
so a separate `libdl.so` dependency is not expected, even with `-ldl`.

## Experiments

Rename the shared library and try to run the program:

```sh
mv libtemperature.so libtemperature.so.bak
./prog
mv libtemperature.so.bak libtemperature.so
```

Unlike the load-time example, the program reaches `main`. Its own error
handling code reports the failure of `dlopen`.

Now change the string `"celsius_to_fahrenheit"` in the first `dlsym` call to
`"unknown_function"`. Run `make` and `./prog` again. Does compilation fail,
or does the error occur when the program is running?

Restore the original function name, then run `make` again. Use `make clean`
to remove the generated files.
