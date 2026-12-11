/* textstat.h - Project 2: Command-Line Text Analysis Tool
 * Constants and function prototypes (definitions are in textstat.cpp). */
#ifndef TEXTSTAT_H
#define TEXTSTAT_H

#include <cstdio>

#define MAX_WORDS 1000   /* max distinct words stored                  */
#define WORD_LEN  32     /* 31 characters + '\0'                       */
#define LINE_SIZE 4096   /* fgets buffer size                          */
#define MIN_TOP   1      /* allowed range for -t N                     */
#define MAX_TOP   50
#define BAR_WIDTH 50     /* longest bar in the -h histogram            */

/* ---- character / string helpers (written by hand) ---- */
char to_lower(char c);
void str_to_lower(char *s);
int  is_word_char(char c);
int  equals_nocase(const char *a, const char *b);
int  is_all_digits(const char *s);

/* ---- word table ---- */
int  add_word(char words[][WORD_LEN], int counts[], int *n, const char *w);
void sort_by_frequency(char words[][WORD_LEN], int counts[], int n);

/* ---- commands (one per option) ---- */
void print_usage(const char *prog);
void cmd_count(FILE *fp);                                   /* -c */
void cmd_find(FILE *fp, const char *word);                  /* -f */
void cmd_top(FILE *fp, int n);                              /* -t */
void cmd_replace(FILE *fp, const char *oldw, const char *neww); /* -r */
void cmd_histogram(FILE *fp);                               /* -h */

#endif
