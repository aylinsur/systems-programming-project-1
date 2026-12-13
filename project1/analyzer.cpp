#include <cstdio>
#include <cstring>
#include <climits>
#include <cfloat>
#include "analyzer.h"

#define BITS 32   
void clearLine(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}
int readInt(const char *prompt, int *out)
{
    int r;
    for (;;) {
        printf("%s", prompt);
        r = scanf("%d", out);        
        if (r == 1) {
            clearLine();
            return 1;
        }
        if (r == EOF)
            return 0;
        printf("  Invalid input! Please enter an integer.\n");
        clearLine();                  
    }
}

void printBinary(unsigned int value, int bits)
{
    int i;
    for (i = bits - 1; i >= 0; i--) {
        putchar('0' + ((value >> i) & 1u));
        if (i % 8 == 0 && i != 0)
            putchar(' ');
    }
}

int isPrime(long long n)
{
    long long i;
    int result = 1;
    if (n < 2)
        return 0;
    for (i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            result = 0;
            break;                     
        }
    }
    return result;
}

int isPerfect(long long n)
{
    long long i, sum = 1;
    if (n < 2)
        return 0;
    for (i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            sum += i;
            if (i != n / i)
                sum += n / i;
        }
    }
    return sum == n;
}

int isPalindrome(long long n)
{
    char buf[32];
    int i, j;
    snprintf(buf, sizeof(buf), "%lld", n);
    for (i = 0, j = (int)strlen(buf) - 1; i < j; i++, j--) {
        if (buf[i] != buf[j])
            break;
    }
    return i >= j;
}

int countOnes(unsigned int value)
{
    int count = 0;
    while (value) {
        value &= value - 1u;
        count++;
    }
    return count;
}

void typeSizeTable(void)
{
    printf("\n%-12s %-5s %-22s %-22s %-22s\n",
           "Type", "Bytes", "Signed min", "Signed max", "Unsigned max");
    printf("------------------------------------------------------------------------------------\n");
    printf("%-12s %-5zu %-22d %-22d %-22u\n", "char",
           sizeof(char), SCHAR_MIN, SCHAR_MAX, (unsigned)UCHAR_MAX);
    printf("%-12s %-5zu %-22d %-22d %-22u\n", "short",
           sizeof(short), SHRT_MIN, SHRT_MAX, (unsigned)USHRT_MAX);
    printf("%-12s %-5zu %-22d %-22d %-22u\n", "int",
           sizeof(int), INT_MIN, INT_MAX, UINT_MAX);
    printf("%-12s %-5zu %-22ld %-22ld %-22lu\n", "long",
           sizeof(long), LONG_MIN, LONG_MAX, ULONG_MAX);
    printf("%-12s %-5zu %-22lld %-22lld %-22llu\n", "long long",
           sizeof(long long), LLONG_MIN, LLONG_MAX, ULLONG_MAX);
    printf("%-12s %-5zu min(+) %-15g max %-18g %s\n", "float",
           sizeof(float), (double)FLT_MIN, (double)FLT_MAX, "n/a");
    printf("%-12s %-5zu min(+) %-15g max %-18g %s\n", "double",
           sizeof(double), DBL_MIN, DBL_MAX, "n/a");
    printf("(float/double: smallest positive normal value and largest value)\n");
}

void numberAnalysis(void)
{
    int n;
    long long m, t;
    int digits = 0, sum = 0;

    if (!readInt("Number: ", &n))
        return;
    m = (n < 0) ? -(long long)n : (long long)n;

    printf("%d is %s and %s.\n", n,
           (n % 2 == 0) ? "even" : "odd",
           (n > 0) ? "positive" : (n < 0) ? "negative" : "zero");
    printf("(prime / perfect / palindrome / digits use |n| = %lld)\n", m);
    printf("Prime      : %s\n", isPrime(m) ? "yes" : "no");
    printf("Perfect    : %s\n", isPerfect(m) ? "yes" : "no");
    printf("Palindrome : %s\n", isPalindrome(m) ? "yes" : "no");

    t = m;
    do {                              
        sum += (int)(t % 10);
        digits++;
        t /= 10;
    } while (t > 0);
    printf("Digits     : %d\n", digits);
    printf("Digit sum  : %d\n", sum);
}

void baseConverter(void)
{
    int n, i, started = 0;

    do {
        if (!readInt("Number (positive): ", &n))
            return;
        if (n <= 0)
            printf("  Please enter a POSITIVE integer.\n");
    } while (n <= 0);

    printf("Base 2 : ");
    for (i = BITS - 1; i >= 0; i--) {
        int bit = (n >> i) & 1;
        if (bit)
            started = 1;
        if (started)
            putchar('0' + bit);
    }
    printf("\nBase 8 : %o\n", (unsigned)n);
    printf("Base 16: %X\n", (unsigned)n);
}

void bitOperations(void)
{
    int a, b, s, n;
    unsigned int ua, ub;

    if (!readInt("First number  (a): ", &a)) return;
    if (!readInt("Second number (b): ", &b)) return;
    do {
        if (!readInt("Shift amount (0-31): ", &s)) return;
    } while (s < 0 || s > 31 ? (printf("  Must be 0..31.\n"), 1) : 0);

    ua = (unsigned int)a;              
    ub = (unsigned int)b;

    printf("\n%-8s %-12d ", "a", a);       printBinary(ua, BITS);
    printf("\n%-8s %-12d ", "b", b);       printBinary(ub, BITS);
    printf("\n%-8s %-12d ", "a & b", a & b); printBinary(ua & ub, BITS);
    printf("\n%-8s %-12d ", "a | b", a | b); printBinary(ua | ub, BITS);
    printf("\n%-8s %-12d ", "a ^ b", a ^ b); printBinary(ua ^ ub, BITS);
    printf("\n%-8s %-12d ", "~a", ~a);       printBinary(~ua, BITS);
    printf("\n%-8s %-12d ", "a << s", (int)(ua << s)); printBinary(ua << s, BITS);
    printf("\n%-8s %-12d ", "a >> s", a >> s);         printBinary((unsigned int)(a >> s), BITS);
    printf("\n\nNumber of 1 bits in a: %d\n", countOnes(ua));

    do {
        if (!readInt("Bit index n for set/clear/toggle (0-31): ", &n)) return;
    } while (n < 0 || n > 31 ? (printf("  Must be 0..31.\n"), 1) : 0);

    printf("set    bit %d: %-11d ", n, (int)(ua | (1u << n)));
    printBinary(ua | (1u << n), BITS);
    printf("\nclear  bit %d: %-11d ", n, (int)(ua & ~(1u << n)));
    printBinary(ua & ~(1u << n), BITS);
    printf("\ntoggle bit %d: %-11d ", n, (int)(ua ^ (1u << n)));
    printBinary(ua ^ (1u << n), BITS);
    printf("\n");
}

void overflowExperiment(void)
{
    int big = INT_MAX;
    unsigned int zero = 0;
    int wrapped = (int)((unsigned int)big + 1u);
    unsigned int under = zero - 1u;

    printf("INT_MAX       = %d\n", big);
    printf("INT_MAX + 1   = %d\n", wrapped);
    printf("  -> The bit pattern 0111...1 becomes 1000...0, which is INT_MIN\n"
           "     in two's complement: the value wraps around to the minimum.\n");
    printf("0u            = %u\n", zero);
    printf("0u - 1        = %u\n", under);
    printf("  -> Unsigned arithmetic is modulo 2^32, so 0 - 1 wraps to\n"
           "     UINT_MAX (all bits set).\n");
}

void divisionExperiment(void)
{
    printf("7 / 2          = %d     (int / int -> integer division, fraction dropped)\n", 7 / 2);
    printf("7.0 / 2        = %.1f   (double / int -> int promoted to double)\n", 7.0 / 2);
    printf("(double)7 / 2  = %.1f   (cast first, then floating-point division)\n", (double)7 / 2);
    printf("7 %% 2          = %d     (remainder of 7 / 2)\n", 7 % 2);
    printf("-7 / 2         = %d    (truncates toward zero, not floor)\n", -7 / 2);
    printf("-7 %% 2         = %d    (remainder takes the sign of the dividend: (a/b)*b + a%%b == a)\n", -7 % 2);
}