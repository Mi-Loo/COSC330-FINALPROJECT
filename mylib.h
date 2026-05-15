/* mylib.h
 * Header for our custom math/utility library.
 * Anything that wants to use these functions has to #include "mylib.h".
 *
 * Somtochukwu Igboeli - COSC 330 Final Project
 */

#ifndef MYLIB_H
#define MYLIB_H

/* basic math operations - take two doubles, return a double */
double my_add(double a, double b);
double my_sub(double a, double b);
double my_mul(double a, double b);

/* divide returns 0.0 if b is zero and sets *err to 1, otherwise *err = 0.
 * I'm using an out-parameter for the error flag because C doesn't have
 * exceptions and I didn't want to make a wrapper struct just for this. */
double my_div(double a, double b, int *err);

/* reverse a string in place. just walks two pointers in from the ends. */
void my_reverse(char *s);

/* nth Fibonacci number (iterative, no recursion - recursion is slow here).
 * returns -1 if n is negative so the shell can show an error. */
long my_fib(int n);

#endif
