/* shell.c
 * Simple menu-driven shell that calls into our custom library (mylib).
 * Compile and link against libmylib.so (the shared library) so the
 * dynamic linker resolves the functions at run time, not link time.
 *
 * Build (using the Makefile): make shell
 * Run:                        LD_LIBRARY_PATH=. ./shell
 *
 * Somtochukwu Igboeli - COSC 330 Final Project
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mylib.h"

#define INPUT_MAX 128

/* helper that prints the menu every loop. keeping it in a function
 * because it'd be ugly to repeat all these printfs in main. */
static void print_menu(void) {
    printf("\n========== mini shell ==========\n");
    printf("  1. Add two numbers\n");
    printf("  2. Subtract two numbers\n");
    printf("  3. Multiply two numbers\n");
    printf("  4. Divide two numbers\n");
    printf("  5. Reverse a string\n");
    printf("  6. Fibonacci (nth number)\n");
    printf("  7. Exit\n");
    printf("================================\n");
    printf("Pick an option: ");
}

/* small helper for reading a line - fgets keeps the trailing newline
 * so we strip it. returns 0 on EOF so the main loop can exit cleanly. */
static int read_line(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) return 0;
    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}

int main(void) {
    char line[INPUT_MAX];
    int choice;

    printf("Welcome! This shell uses libmylib.so (shared library).\n");

    while (1) {
        print_menu();

        if (!read_line(line, sizeof(line))) {
            printf("\n(end of input - exiting)\n");
            break;
        }

        /* sscanf returns the number of items it matched. if it didn't
         * get a number then the user typed garbage so reprompt. */
        if (sscanf(line, "%d", &choice) != 1) {
            printf("Please type a number from the menu.\n");
            continue;
        }

        if (choice == 7) {
            printf("Bye.\n");
            break;
        }

        /* the math options all need two numbers, so handle them together */
        if (choice >= 1 && choice <= 4) {
            double a, b;
            printf("Enter first number:  ");
            if (!read_line(line, sizeof(line)) || sscanf(line, "%lf", &a) != 1) {
                printf("Bad number, try again.\n");
                continue;
            }
            printf("Enter second number: ");
            if (!read_line(line, sizeof(line)) || sscanf(line, "%lf", &b) != 1) {
                printf("Bad number, try again.\n");
                continue;
            }

            if (choice == 1) {
                printf("Result: %g\n", my_add(a, b));
            } else if (choice == 2) {
                printf("Result: %g\n", my_sub(a, b));
            } else if (choice == 3) {
                printf("Result: %g\n", my_mul(a, b));
            } else {
                int err = 0;
                double r = my_div(a, b, &err);
                if (err) {
                    printf("Error: can't divide by zero.\n");
                } else {
                    printf("Result: %g\n", r);
                }
            }
        }
        else if (choice == 5) {
            printf("Enter a string: ");
            if (!read_line(line, sizeof(line))) {
                printf("No input.\n");
                continue;
            }
            my_reverse(line);
            printf("Reversed: %s\n", line);
        }
        else if (choice == 6) {
            int n;
            printf("Enter n (0 or positive): ");
            if (!read_line(line, sizeof(line)) || sscanf(line, "%d", &n) != 1) {
                printf("Bad number.\n");
                continue;
            }
            long r = my_fib(n);
            if (r < 0) {
                printf("n has to be non-negative.\n");
            } else {
                printf("fib(%d) = %ld\n", n, r);
            }
        }
        else {
            printf("Not a valid option.\n");
        }
    }

    return 0;
}
