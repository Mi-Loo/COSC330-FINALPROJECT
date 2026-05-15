# Makefile for the Part 1 shell + custom library.
# Builds three things:
#   libmylib.a   - static library (archive of object files)
#   libmylib.so  - dynamic / shared library
#   shell        - the menu program, linked against libmylib.so
#
# Usage:
#   make           # builds everything
#   make static    # just the .a
#   make dynamic   # just the .so
#   make shell     # builds .so first, then the shell program
#   make clean     # removes build outputs
#   make run       # builds and runs (sets LD_LIBRARY_PATH for you)
#
# Somtochukwu Igboeli - COSC 330

CC      = gcc
CFLAGS  = -Wall -Wextra -O2
# -fPIC = position independent code, required for shared libraries
PICFLAGS = -fPIC

.PHONY: all static dynamic shell clean run

all: static dynamic shell

# --- static library ------------------------------------------------------
# Step 1: compile mylib.c to an object file
# Step 2: ar packs object files into an archive (.a)
static: libmylib.a

mylib_static.o: mylib.c mylib.h
	$(CC) $(CFLAGS) -c mylib.c -o mylib_static.o

libmylib.a: mylib_static.o
	ar rcs libmylib.a mylib_static.o

# --- dynamic / shared library --------------------------------------------
# Have to use -fPIC so the code can be loaded at any address.
# Then -shared tells the linker to produce a .so instead of an executable.
dynamic: libmylib.so

mylib_pic.o: mylib.c mylib.h
	$(CC) $(CFLAGS) $(PICFLAGS) -c mylib.c -o mylib_pic.o

libmylib.so: mylib_pic.o
	$(CC) -shared -o libmylib.so mylib_pic.o

# --- shell program -------------------------------------------------------
# -L. tells the linker to look in the current dir
# -lmylib means link against libmylib.so (libmylib.so must exist already)
# -Wl,-rpath,. embeds the current dir into the binary so it can find the
#  .so at run time without needing LD_LIBRARY_PATH (still set it for safety
#  when grading on a different machine).
shell: shell.c libmylib.so
	$(CC) $(CFLAGS) shell.c -L. -lmylib -Wl,-rpath,. -o shell

run: shell
	LD_LIBRARY_PATH=. ./shell

clean:
	rm -f *.o *.a *.so shell
