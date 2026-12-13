/* recursion.cpp - Project 3: recursive implementations */
#include <cstdio>
#include "recursion.h"

/* n! recursively. Prints an error for negative n.
 * Parameters: n - non-negative integer.
 * Returns: n!, or 0 for negative n (0 is never a valid factorial).
 * Note: the result silently wraps around for n > 20 (unsigned long long). */
unsigned long long factorial(int n)
{
    if (n < 0) {
        printf("Error: factorial is not defined for negative numbers (n = %d)\n", n);
        return 0;
    }
    if (n <= 1)
        return 1;
    return (unsigned long long)n * factorial(n - 1);
}

/* Fibonacci number by the plain recursive definition.
 * Parameters: n - index (>= 0); calls - counter, incremented on EVERY call
 *             (passed by pointer, so no global variable is needed).
 * Returns: fib(n), or -1 for negative n. */
long long fib(int n, long *calls)
{
    (*calls)++;
    if (n < 0) {
        printf("Error: Fibonacci is not defined for negative n (%d)\n", n);
        return -1;
    }
    if (n < 2)
        return n;
    return fib(n - 1, calls) + fib(n - 2, calls);
}

/* Fills a memo array with -1 ("not computed yet").
 * Parameters: memo - array; size - number of elements.  Returns: nothing. */
void initMemo(long long memo[], int size)
{
    int i;
    for (i = 0; i < size; i++)
        memo[i] = -1;
}

/* Memoized Fibonacci: every value is computed once and stored in memo[].
 * Parameters: n - index (0..MAX_FIB); memo - array of at least n + 1 elements
 *             initialised with initMemo; calls - call counter.
 * Returns: fib(n), or -1 for negative n. */
long long fibMemo(int n, long long memo[], long *calls)
{
    (*calls)++;
    if (n < 0) {
        printf("Error: Fibonacci is not defined for negative n (%d)\n", n);
        return -1;
    }
    if (n < 2)
        return n;
    if (memo[n] != -1)
        return memo[n];                    /* already known: no more recursion */
    memo[n] = fibMemo(n - 1, memo, calls) + fibMemo(n - 2, memo, calls);
    return memo[n];
}

/* a * b using only addition: a*b = a + a*(b-1).
 * Parameters: a, b - factors (keep |b| modest: recursion depth is |b|).
 * Returns: the product. */
long long multiply(int a, int b)
{
    if (b < 0)
        return multiply(-a, -b);           /* make b non-negative */
    if (b == 0)
        return 0;
    return a + multiply(a, b - 1);
}

/* x^n by fast exponentiation: x^n = (x^(n/2))^2, times x when n is odd.
 * Needs only O(log n) calls.
 * Parameters: x - base; n - integer exponent (negative gives 1 / x^|n|).
 * Returns: x to the power n. */
double power(double x, int n)
{
    double half;
    if (n < 0)
        return 1.0 / power(x, -n);
    if (n == 0)
        return 1.0;
    half = power(x, n / 2);
    if (n % 2 == 0)
        return half * half;
    return half * half * x;
}

/* Greatest common divisor by Euclid: gcd(a, b) = gcd(b, a mod b).
 * Parameters: a, b - integers.  Returns: gcd as a non-negative number. */
int gcd(int a, int b)
{
    if (b == 0)
        return (a < 0) ? -a : a;
    return gcd(b, a % b);
}

/* Binary search on a sorted array: look at the middle, then one half.
 * Parameters: a - sorted array; lo, hi - inclusive search range; key - value.
 * Returns: index of key, or -1 if not found. */
int binarySearch(const int a[], int lo, int hi, int key)
{
    int mid;
    if (lo > hi)
        return -1;
    mid = lo + (hi - lo) / 2;              /* avoids overflow of lo + hi */
    if (a[mid] == key)
        return mid;
    if (key < a[mid])
        return binarySearch(a, lo, mid - 1, key);
    return binarySearch(a, mid + 1, hi, key);
}

/* Reverses s[lo..hi] in place: swap the ends, then move inward.
 * Parameters: s - character array; lo, hi - first and last index.
 * Returns: nothing (the caller's array is modified). */
void reverse(char s[], int lo, int hi)
{
    char tmp;
    if (lo >= hi)
        return;
    tmp = s[lo];
    s[lo] = s[hi];
    s[hi] = tmp;
    reverse(s, lo + 1, hi - 1);
}

/* Towers of Hanoi: move n-1 disks aside, move the largest, move n-1 back.
 * Prints every move.
 * Parameters: n - number of disks; from, to, via - peg names.
 * Returns: number of moves made (2^n - 1). */
long hanoi(int n, char from, char to, char via)
{
    long moves;
    if (n <= 0)
        return 0;
    moves = hanoi(n - 1, from, via, to);
    printf("Move disk %d from %c to %c\n", n, from, to);
    moves++;
    moves += hanoi(n - 1, via, to, from);
    return moves;
}
