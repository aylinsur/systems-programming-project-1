/* iterative.cpp - Project 3: iterative implementations of the same problems */
#include <cstdio>
#include <climits>
#include "iterative.h"

/* n! with a loop. Prints an error for negative n.
 * Parameters: n - non-negative integer.
 * Returns: n!, or 0 for negative n. Wraps around silently for n > 20. */
unsigned long long factorialIter(int n)
{
    unsigned long long result = 1;
    int i;
    if (n < 0) {
        printf("Error: factorial is not defined for negative numbers (n = %d)\n", n);
        return 0;
    }
    for (i = 2; i <= n; i++)
        result *= (unsigned long long)i;
    return result;
}

/* Finds the smallest n for which n! no longer fits in unsigned long long.
 * Before multiplying f by n it tests f > ULLONG_MAX / n.
 * Parameters: none.  Returns: that n (21 on 64-bit unsigned long long). */
int factorialOverflowAt(void)
{
    unsigned long long f = 1;
    int n;
    for (n = 2; ; n++) {
        if (f > ULLONG_MAX / (unsigned long long)n)
            break;                         /* f * n would overflow */
        f *= (unsigned long long)n;
    }
    return n;
}

/* Fibonacci with a loop (two running values).
 * Parameters: n - index (0..MAX_FIB).  Returns: fib(n), or -1 for negative n. */
long long fibIter(int n)
{
    long long a = 0, b = 1, t;
    int i;
    if (n < 0) {
        printf("Error: Fibonacci is not defined for negative n (%d)\n", n);
        return -1;
    }
    for (i = 0; i < n; i++) {
        t = a + b;
        a = b;
        b = t;
    }
    return a;
}

/* a * b by repeated addition in a loop.
 * Parameters: a, b - factors.  Returns: the product. */
long long multiplyIter(int a, int b)
{
    long long result = 0;
    int i;
    if (b < 0) {
        a = -a;
        b = -b;
    }
    for (i = 0; i < b; i++)
        result += a;
    return result;
}

/* x^n by square-and-multiply, scanning the bits of the exponent.
 * Parameters: x - base; n - integer exponent (may be negative).
 * Returns: x to the power n. */
double powerIter(double x, int n)
{
    double result = 1.0, base = x;
    unsigned int e = (n < 0) ? 0u - (unsigned int)n : (unsigned int)n;
    while (e > 0) {
        if (e & 1u)
            result *= base;
        base *= base;
        e >>= 1;
    }
    return (n < 0) ? 1.0 / result : result;
}

/* Euclid's algorithm with a loop.
 * Parameters: a, b - integers.  Returns: gcd as a non-negative number. */
int gcdIter(int a, int b)
{
    int t;
    while (b != 0) {
        t = a % b;
        a = b;
        b = t;
    }
    return (a < 0) ? -a : a;
}

/* Binary search with a loop.
 * Parameters: a - sorted array; n - number of elements; key - value.
 * Returns: index of key, or -1 if not found. */
int binarySearchIter(const int a[], int n, int key)
{
    int lo = 0, hi = n - 1, mid;
    while (lo <= hi) {
        mid = lo + (hi - lo) / 2;
        if (a[mid] == key)
            return mid;
        if (key < a[mid])
            hi = mid - 1;
        else
            lo = mid + 1;
    }
    return -1;
}

/* Reverses s[lo..hi] in place with a loop.
 * Parameters: s - character array; lo, hi - first and last index.
 * Returns: nothing. */
void reverseIter(char s[], int lo, int hi)
{
    char tmp;
    while (lo < hi) {
        tmp = s[lo];
        s[lo] = s[hi];
        s[hi] = tmp;
        lo++;
        hi--;
    }
}

/* Towers of Hanoi without recursion. Three arrays act as the pegs. The moves
 * alternate: odd moves shift the smallest disk (direction depends on whether n
 * is odd or even), even moves make the only legal move between the other two
 * pegs. It produces exactly the same moves as hanoi().
 * Parameters: n - number of disks (1..MAX_DISKS); from, to, via - peg names.
 * Returns: number of moves (2^n - 1), or 0 for invalid n. */
long hanoiIter(int n, char from, char to, char via)
{
    int pegs[3][MAX_DISKS];
    int top[3] = {0, 0, 0};
    char label[3];
    int small = 0, next, x, y, a, b, disk, i;
    long total, move;

    if (n <= 0 || n > MAX_DISKS)
        return 0;
    label[0] = from;
    label[1] = via;
    label[2] = to;
    for (i = n; i >= 1; i--)
        pegs[0][top[0]++] = i;             /* all disks start on 'from' */

    total = (1L << n) - 1;
    for (move = 1; move <= total; move++) {
        if (move % 2 == 1) {               /* move the smallest disk */
            next = (n % 2 == 1) ? (small + 2) % 3 : (small + 1) % 3;
            top[small]--;
            pegs[next][top[next]++] = 1;
            printf("Move disk 1 from %c to %c\n", label[small], label[next]);
            small = next;
        } else {                           /* the only legal other move */
            x = (small + 1) % 3;
            y = (small + 2) % 3;
            if (top[x] == 0) {
                a = y; b = x;
            } else if (top[y] == 0) {
                a = x; b = y;
            } else if (pegs[x][top[x] - 1] < pegs[y][top[y] - 1]) {
                a = x; b = y;
            } else {
                a = y; b = x;
            }
            disk = pegs[a][--top[a]];
            pegs[b][top[b]++] = disk;
            printf("Move disk %d from %c to %c\n", disk, label[a], label[b]);
        }
    }
    return total;
}
