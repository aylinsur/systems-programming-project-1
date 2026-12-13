/* recursion.h - Project 3: recursive versions (definitions in recursion.cpp) */
#ifndef RECURSION_H
#define RECURSION_H

#define MAX_FIB 92   /* largest n whose Fibonacci number fits in long long */

unsigned long long factorial(int n);
long long fib(int n, long *calls);                       /* counts calls  */
long long fibMemo(int n, long long memo[], long *calls); /* memoized      */
void initMemo(long long memo[], int size);
long long multiply(int a, int b);                        /* addition only */
double power(double x, int n);                           /* fast power    */
int gcd(int a, int b);
int binarySearch(const int a[], int lo, int hi, int key);
void reverse(char s[], int lo, int hi);
long hanoi(int n, char from, char to, char via);

#endif
