/* main.cpp - Project 1: menu loop (do...while + switch) */
#include <cstdio>
#include "analyzer.h"

/* Program entry: shows the menu until the user enters 0.
 * Returns: 0 on normal exit. */
int main(void)
{
    int choice;

    do {
        printf("\n===== Number Analyzer and Bit Calculator =====\n"
               "1. Type size table\n"
               "2. Number analysis\n"
               "3. Base converter\n"
               "4. Bit operations\n"
               "5. Overflow experiment\n"
               "6. Integer division and type conversion\n"
               "0. Exit\n");
        if (!readInt("Choice: ", &choice))
            break;                     /* EOF: leave the loop */

        switch (choice) {
        case 1: typeSizeTable();      break;
        case 2: numberAnalysis();     break;
        case 3: baseConverter();      break;
        case 4: bitOperations();      break;
        case 5: overflowExperiment(); break;
        case 6: divisionExperiment(); break;
        case 0: printf("Goodbye!\n"); break;
        default: printf("Unknown option, try again.\n");
        }
    } while (choice != 0);

    return 0;
}