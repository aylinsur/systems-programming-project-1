/* main.cpp - Project 2: argument checking and command dispatch */
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include "textstat.h"

/* Program entry. Usage errors exit with status 1, file errors with status 2.
 * Parameters: argc, argv - command-line arguments.  Returns: exit status. */
int main(int argc, char *argv[])
{
    FILE *fp;
    const char *opt;
    int n = 0, i;
    char mode = 0;

    if (argc < 3) {
        print_usage(argv[0]);
        return 1;
    }
    opt = argv[2];

    /* ---- validate the arguments BEFORE touching the file ---- */
    if (strcmp(opt, "-c") == 0 && argc == 3) {
        mode = 'c';
    } else if (strcmp(opt, "-h") == 0 && argc == 3) {
        mode = 'h';
    } else if (strcmp(opt, "-f") == 0 && argc == 4) {
        if (argv[3][0] != '\0' && strlen(argv[3]) < LINE_SIZE)
            mode = 'f';
    } else if (strcmp(opt, "-t") == 0 && argc == 4) {
        if (is_all_digits(argv[3]) && strlen(argv[3]) <= 4) {
            n = atoi(argv[3]);
            if (n >= MIN_TOP && n <= MAX_TOP)
                mode = 't';
        }
    } else if (strcmp(opt, "-r") == 0 && argc == 5) {
        if (argv[3][0] != '\0' && strlen(argv[3]) < WORD_LEN) {
            mode = 'r';
            for (i = 0; argv[3][i] != '\0'; i++)   /* old must be one word */
                if (!is_word_char(argv[3][i]))
                    mode = 0;
        }
    }
    if (mode == 0) {
        print_usage(argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "%s: cannot open '%s'\n", argv[0], argv[1]);
        return 2;
    }

    switch (mode) {
    case 'c': cmd_count(fp);                    break;
    case 'f': cmd_find(fp, argv[3]);            break;
    case 't': cmd_top(fp, n);                   break;
    case 'r': cmd_replace(fp, argv[3], argv[4]); break;
    case 'h': cmd_histogram(fp);                break;
    }

    fclose(fp);
    return 0;
}
