/* mylib.c
 * Implementation of the small math/utility library used by the shell.
 *
 * Compiled two ways via the Makefile:
 *   - libmylib.a  (static archive - linker copies code into the binary)
 *   - libmylib.so (shared object - loaded at run time by the dynamic linker)
 *
 * Somtochukwu Igboeli - COSC 330 Final Project
 */

#include <string.h>
#include "mylib.h"

double my_add(double a, double b) {
    return a + b;
}

double my_sub(double a, double b) {
    return a - b;
}

double my_mul(double a, double b) {
    return a * b;
}

double my_div(double a, double b, int *err) {
    /* checking for divide-by-zero before doing the division.
     * the caller looks at *err to know whether the result is meaningful. */
    if (b == 0.0) {
        *err = 1;
        return 0.0;
    }
    *err = 0;
    return a / b;
}

void my_reverse(char *s) {
    if (s == NULL) return;

    int len = strlen(s);
    /* two index walk from both ends, swap until they meet in the middle.
     * length / 2 iterations - odd-length strings leave the middle alone. */
    for (int i = 0, j = len - 1; i < j; i++, j--) {
        char tmp = s[i];
        s[i] = s[j];
        s[j] = tmp;
    }
}

long my_fib(int n) {
    if (n < 0) return -1;
    if (n == 0) return 0;
    if (n == 1) return 1;

    /* iterative version - keeps the last two numbers and slides forward.
     * way faster than the recursive version we did in class. */
    long prev = 0, curr = 1;
    for (int i = 2; i <= n; i++) {
        long next = prev + curr;
        prev = curr;
        curr = next;
    }
    return curr;
}
