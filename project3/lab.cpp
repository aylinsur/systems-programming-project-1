/* lab.cpp - Project 3: demos comparing recursive and iterative versions */
#include <cstdio>
#include <cstring>
#include <ctime>
#include "recursion.h"
#include "iterative.h"
#include "lab.h"

#define TEXT_SIZE 100
#define LIMIT_MULT 10000    /* recursion depth of multiply is |b| */
#define LIMIT_FACT 1000
#define LIMIT_POW  1000
#define LIMIT_HANOI 8

/* ------------------------------ input helpers ------------------------------ */

/* Discards the rest of the current input line.  Returns: nothing. */
static void clearLine(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/* Asks for an int until scanf succeeds (return value is checked).
 * Parameters: prompt - text; out - result.  Returns: 1 ok, 0 on EOF. */
static int readInt(const char *prompt, int *out)
{
    int r;
    for (;;) {
        printf("%s", prompt);
        r = scanf("%d", out);
        if (r == 1) { clearLine(); return 1; }
        if (r == EOF) return 0;
        printf("  Invalid input! Please enter an integer.\n");
        clearLine();
    }
}

/* Asks for a double until scanf succeeds.
 * Parameters: prompt - text; out - result.  Returns: 1 ok, 0 on EOF. */
static int readDouble(const char *prompt, double *out)
{
    int r;
    for (;;) {
        printf("%s", prompt);
        r = scanf("%lf", out);
        if (r == 1) { clearLine(); return 1; }
        if (r == EOF) return 0;
        printf("  Invalid input! Please enter a number.\n");
        clearLine();
    }
}

/* ------------------------------- the demos -------------------------------- */

/* Computes n! both ways and compares.
 * Parameters: n - value (negative prints an error message).  Returns: nothing. */
void labFactorial(int n)
{
    unsigned long long r, it;
    printf("--- factorial(%d) ---\n", n);
    r = factorial(n);
    it = factorialIter(n);
    if (n >= 0) {
        printf("recursive: %llu\niterative: %llu\n", r, it);
        if (n > 20)
            printf("(n > 20: the true value does not fit in 64 bits, this is the wrapped result)\n");
    }
}

/* Shows where unsigned long long overflows for n!.  Returns: nothing. */
void labFactorialOverflow(void)
{
    int n = factorialOverflowAt();
    printf("--- factorial overflow ---\n");
    printf("%d! = %llu (largest that fits, ULLONG_MAX is 18446744073709551615)\n",
           n - 1, factorialIter(n - 1));
    printf("%d! = %llu (WRAPPED; the true value is 51090942171709440000)\n",
           n, factorialIter(n));
    printf("=> unsigned long long overflows at n = %d\n", n);
}

/* Elapsed time in microseconds per repetition.
 * Parameters: start, end - clock() values; reps - number of repetitions.
 * Returns: average microseconds. */
static double perRunUs(clock_t start, clock_t end, long reps)
{
    return (double)(end - start) * 1e6 / (double)CLOCKS_PER_SEC / (double)reps;
}

/* Prints call counts and running times of recursive, iterative and memoized
 * Fibonacci for n = 10, 20, 30, 35. Fast versions are repeated many times and
 * averaged, because clock() is too coarse to time a single microsecond run.
 * Parameters: none.  Returns: nothing. */
void labFibonacciTable(void)
{
    const int ns[4] = {10, 20, 30, 35};
    long long memo[MAX_FIB + 1];
    volatile long long sink = 0;           /* keeps results "used" */
    int i;
    long k, reps, calls, callsMemo;
    long long r1 = 0, r2 = 0, r3 = 0;
    double t1, t2, t3;
    clock_t t0;

    printf("--- Fibonacci: recursive vs iterative vs memoized ---\n");
    printf("%3s %10s | %12s %12s | %6s %10s | %6s %10s | %s\n",
           "n", "fib(n)", "rec calls", "rec us/run", "it", "it us/run",
           "memo", "memo us/run", "same");
    printf("---------------------------------------------------------------"
           "----------------------------------\n");
    for (i = 0; i < 4; i++) {
        int n = ns[i];
        reps = (n <= 20) ? 1000 : (n <= 30) ? 10 : 1;

        t0 = clock();
        for (k = 0; k < reps; k++) {
            calls = 0;
            r1 = fib(n, &calls);
        }
        t1 = perRunUs(t0, clock(), reps);
        sink += r1;

        t0 = clock();
        for (k = 0; k < 100000; k++)
            r2 = fibIter(n);
        t2 = perRunUs(t0, clock(), 100000);
        sink += r2;

        t0 = clock();
        for (k = 0; k < 100000; k++) {
            initMemo(memo, n + 1);
            callsMemo = 0;
            r3 = fibMemo(n, memo, &callsMemo);
        }
        t3 = perRunUs(t0, clock(), 100000);
        sink += r3;

        printf("%3d %10lld | %12ld %12.3f | %6d %10.3f | %6ld %10.3f | %s\n",
               n, r1, calls, t1, 1, t2, callsMemo, t3,
               (r1 == r2 && r2 == r3) ? "yes" : "NO");
    }
    printf("(iterative = 1 function call with n loop steps; times are averages "
           "of 1000/10/1 runs for recursive, 100000 for the others)\n");
    (void)sink;
}

/* Multiplies using addition only, recursively and with a loop.
 * Parameters: a, b - factors.  Returns: nothing. */
void labMultiply(int a, int b)
{
    printf("--- multiply(%d, %d) ---\nrecursive: %lld\niterative: %lld\n",
           a, b, multiply(a, b), multiplyIter(a, b));
}

/* Computes x^n recursively and iteratively.
 * Parameters: x - base; n - exponent.  Returns: nothing. */
void labPower(double x, int n)
{
    printf("--- power(%g, %d) ---\nrecursive: %.10g\niterative: %.10g\n",
           x, n, power(x, n), powerIter(x, n));
}

/* Computes gcd recursively and iteratively.
 * Parameters: a, b - integers.  Returns: nothing. */
void labGcd(int a, int b)
{
    printf("--- gcd(%d, %d) ---\nrecursive: %d\niterative: %d\n",
           a, b, gcd(a, b), gcdIter(a, b));
}

/* Searches key in a fixed sorted array with both versions.
 * Parameters: key - value to find.  Returns: nothing. */
void labBinarySearch(int key)
{
    const int sorted[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    const int n = (int)(sizeof(sorted) / sizeof(sorted[0]));
    int i;

    printf("--- binarySearch(%d) in {", key);
    for (i = 0; i < n; i++)
        printf("%d%s", sorted[i], i < n - 1 ? ", " : "");
    printf("} ---\n");
    printf("recursive index: %d\niterative index: %d   (-1 = not found)\n",
           binarySearch(sorted, 0, n - 1, key), binarySearchIter(sorted, n, key));
}

/* Reverses a copy of text with both versions (each on its own copy).
 * Parameters: text - string shorter than TEXT_SIZE.  Returns: nothing. */
void labReverse(const char *text)
{
    char a[TEXT_SIZE], b[TEXT_SIZE];
    int len;

    strncpy(a, text, TEXT_SIZE - 1);
    a[TEXT_SIZE - 1] = '\0';
    memcpy(b, a, sizeof(a));
    len = (int)strlen(a);
    reverse(a, 0, len - 1);
    reverseIter(b, 0, len - 1);
    printf("--- reverse(\"%s\") ---\nrecursive: %s\niterative: %s\n", text, a, b);
}

/* Prints the Hanoi moves from both versions and their move counts.
 * Parameters: n - number of disks (1..LIMIT_HANOI).  Returns: nothing. */
void labHanoi(int n)
{
    long m1, m2;
    printf("--- hanoi(%d, A, C, B) recursive ---\n", n);
    m1 = hanoi(n, 'A', 'C', 'B');
    printf("--- hanoi(%d, A, C, B) iterative ---\n", n);
    m2 = hanoiIter(n, 'A', 'C', 'B');
    printf("moves: recursive %ld, iterative %ld (2^%d - 1 = %ld)\n",
           m1, m2, n, (1L << n) - 1);
}

/* The twice example from class (Lecture 7): the parameter is a copy.
 * Arrays behave differently: the callee receives the address of the array.
 * Parameters: none.  Returns: nothing. */
static int twice(int x)
{
    x = x + x;                             /* modifies only the local copy */
    return x;
}

void labPassByValue(void)
{
    int x = 10, y;
    char s[] = "abc";

    printf("--- pass by value ---\n");
    y = twice(x);
    printf("x = %d, y = twice(x) = %d   -> x is unchanged\n", x, y);
    reverse(s, 0, 2);
    printf("array \"abc\" after reverse(s, 0, 2): \"%s\"   -> the array WAS changed "
           "(only its address was copied)\n", s);
}

/* Runs every demo with built-in sample inputs (handy for screenshots).
 * Parameters: none.  Returns: nothing. */
void runAllDemos(void)
{
    labFactorial(5);
    labFactorial(-3);
    labFactorialOverflow();
    labFibonacciTable();
    labMultiply(7, -6);
    labPower(2, 10);
    labPower(2, -3);
    labGcd(48, 18);
    labBinarySearch(23);
    labBinarySearch(50);
    labReverse("Recursion");
    labHanoi(3);
    labPassByValue();
}

/* Menu loop: do...while with switch, validated input.
 * Parameters: none.  Returns: nothing. */
void runMenu(void)
{
    int choice, a, b;
    double x;
    char text[TEXT_SIZE];
    size_t len;

    do {
        printf("\n===== Recursion Lab =====\n"
               " 1. Factorial (+ overflow experiment)\n"
               " 2. Fibonacci table (recursive / iterative / memoized)\n"
               " 3. Multiply (addition only)\n"
               " 4. Power (fast exponentiation)\n"
               " 5. GCD\n"
               " 6. Binary search\n"
               " 7. Reverse a string\n"
               " 8. Towers of Hanoi\n"
               " 9. Pass by value test\n"
               "10. Run all demos\n"
               " 0. Exit\n");
        if (!readInt("Choice: ", &choice))
            break;
        switch (choice) {
        case 1:
            if (!readInt("n: ", &a)) return;
            if (a > LIMIT_FACT) printf("  n must be <= %d.\n", LIMIT_FACT);
            else { labFactorial(a); labFactorialOverflow(); }
            break;
        case 2: labFibonacciTable(); break;
        case 3:
            if (!readInt("a: ", &a) || !readInt("b: ", &b)) return;
            if (a < -LIMIT_MULT || a > LIMIT_MULT || b < -LIMIT_MULT || b > LIMIT_MULT)
                printf("  Keep both numbers within +-%d (recursion depth).\n", LIMIT_MULT);
            else labMultiply(a, b);
            break;
        case 4:
            if (!readDouble("x: ", &x) || !readInt("n: ", &b)) return;
            if (b < -LIMIT_POW || b > LIMIT_POW) printf("  |n| must be <= %d.\n", LIMIT_POW);
            else if (x == 0.0 && b < 0) printf("  0 to a negative power is undefined.\n");
            else labPower(x, b);
            break;
        case 5:
            if (!readInt("a: ", &a) || !readInt("b: ", &b)) return;
            labGcd(a, b);
            break;
        case 6:
            if (!readInt("key: ", &a)) return;
            labBinarySearch(a);
            break;
        case 7:
            printf("Text (max %d chars): ", TEXT_SIZE - 1);
            if (fgets(text, sizeof(text), stdin) == NULL) return;
            len = strlen(text);
            if (len > 0 && text[len - 1] == '\n') text[len - 1] = '\0';
            if (text[0] == '\0') printf("  Empty text.\n");
            else labReverse(text);
            break;
        case 8:
            if (!readInt("Number of disks: ", &a)) return;
            if (a < 1 || a > LIMIT_HANOI) printf("  Choose 1..%d disks.\n", LIMIT_HANOI);
            else labHanoi(a);
            break;
        case 9: labPassByValue(); break;
        case 10: runAllDemos(); break;
        case 0: printf("Goodbye!\n"); break;
        default: printf("Unknown option, try again.\n");
        }
    } while (choice != 0);
}
