/* analyzer.h - Project 1: Number Analyzer and Bit Calculator
 * Function prototypes (definitions are in analyzer.cpp). */
#ifndef ANALYZER_H
#define ANALYZER_H

/* ---- input helpers ---- */
int  readInt(const char *prompt, int *out);   /* 1 = ok, 0 = EOF */
void clearLine(void);

/* ---- helpers ---- */
void printBinary(unsigned int value, int bits);
int  isPrime(long long n);
int  isPerfect(long long n);
int  isPalindrome(long long n);
int  countOnes(unsigned int value);

/* ---- menu options (one function each) ---- */
void typeSizeTable(void);        /* 1 */
void numberAnalysis(void);       /* 2 */
void baseConverter(void);        /* 3 */
void bitOperations(void);        /* 4 */
void overflowExperiment(void);   /* 5 */
void divisionExperiment(void);   /* 6 */

#endif