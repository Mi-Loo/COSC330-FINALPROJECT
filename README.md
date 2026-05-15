# Part 1 – Interactive Shell with Static & Dynamic Libraries

This part is a small menu-driven shell program (`shell.c`) that calls into a
custom library I wrote (`mylib.c` / `mylib.h`). The library is built two
different ways using the `Makefile`:

- `libmylib.a` – static library
- `libmylib.so` – shared (dynamic) library

The shell is linked against the shared `.so` version, so the dynamic linker
loads it at run time.

## Files

| File | What it is |
|------|------------|
| `mylib.h` | Header with the function declarations |
| `mylib.c` | The actual library code (add, sub, mul, div, reverse, fib) |
| `shell.c` | The menu program that calls the library |
| `Makefile` | Builds the static lib, the shared lib, and the shell |

## How to build and run

```bash
make           # builds libmylib.a, libmylib.so, and shell
./shell        # the Makefile bakes in -Wl,-rpath,. so it finds the .so
```

If your environment ignores rpath for some reason, set the path manually:

```bash
LD_LIBRARY_PATH=. ./shell
```

To clean everything up:

```bash
make clean
```

You can also build just one piece if you want:

```bash
make static    # only libmylib.a
make dynamic   # only libmylib.so
```

## Confirming the shell really uses the shared library

After building, run `ldd ./shell` and you should see a line like:

```
libmylib.so => ./libmylib.so (0x00007f...)
```

That proves the shell isn't using a static copy – it's resolving the
functions through the `.so` at run time.

## Menu options

1. Add two numbers
2. Subtract two numbers
3. Multiply two numbers
4. Divide two numbers (handles divide-by-zero)
5. Reverse a string
6. Fibonacci (nth number, iterative)
7. Exit

## Notes on the library questions

**Static library (`.a`)** – an archive of `.o` files. At link time, `gcc`
copies the code my program uses out of `libmylib.a` and bakes it into the
final executable. Pros: the binary is self-contained, no missing-library
problems when you ship it. Cons: bigger executable, and if I fix a bug in
the library I have to rebuild every program that uses it. Real example:
`libc.a` on Linux (the static glibc archive).

**Dynamic / shared library (`.so`)** – not copied into the executable. The
binary just records "I need libmylib.so". The dynamic linker
(`/lib64/ld-linux-x86-64.so.2`) finds and loads it when the program starts.
Pros: smaller executable, one bug fix in the library helps every program,
multiple programs share the same physical memory pages. Cons: you can hit
"library not found" errors at run time if the search path is wrong.
Real examples: `libc.so.6`, `libssl.so.3`, `libpthread.so.0`.

**`.so` vs `.dll`** – they do the same job on different operating systems.
`.so` (shared object) is the Linux/Unix form, loaded by `ld-linux.so`.
`.dll` (dynamic-link library) is the Windows form, loaded by the Windows
PE loader. The file formats are completely different (ELF vs PE), but the
idea is the same: code that lives in a separate file and gets pulled in at
run time instead of link time.
