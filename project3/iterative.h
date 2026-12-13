/* iterative.h - Project 3: loop-based versions (definitions in iterative.cpp) */
#ifndef ITERATIVE_H
#define ITERATIVE_H

#define MAX_DISKS 20   /* capacity of the explicit peg stacks in hanoiIter */

unsigned long long factorialIter(int n);
int factorialOverflowAt(void);       /* first n whose n! does not fit */
long long fibIter(int n);
long long multiplyIter(int a, int b);
double powerIter(double x, int n);
int gcdIter(int a, int b);
int binarySearchIter(const int a[], int n, int key);
void reverseIter(char s[], int lo, int hi);
long hanoiIter(int n, char from, char to, char via);

#endif
