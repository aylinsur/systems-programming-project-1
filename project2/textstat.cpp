/* textstat.cpp - Project 2: Command-Line Text Analysis Tool
 * A "word" is a maximal run of letters/digits (isalnum). All files are read
 * line by line with fgets into fixed-size char arrays; no STL is used. */
#include <cstdio>
#include <cstring>
#include <cctype>
#include "textstat.h"

/* Converts one character to lower case (ASCII letters only).
 * Parameters: c - character.  Returns: lower-case version of c. */
char to_lower(char c)
{
    if (c >= 'A' && c <= 'Z')
        return (char)(c - 'A' + 'a');
    return c;
}

/* Converts a string to lower case in place.
 * Parameters: s - '\0'-terminated string.  Returns: nothing. */
void str_to_lower(char *s)
{
    for (; *s != '\0'; s++)
        *s = to_lower(*s);
}

/* Tells whether c can be part of a word (letter or digit).
 * Parameters: c - character.  Returns: 1 if word character, else 0. */
int is_word_char(char c)
{
    return isalnum((unsigned char)c) != 0;
}

/* Case-insensitive string equality.
 * Parameters: a, b - '\0'-terminated strings.  Returns: 1 if equal, else 0. */
int equals_nocase(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0') {
        if (to_lower(*a) != to_lower(*b))
            return 0;
        a++;
        b++;
    }
    return *a == *b;
}

/* Checks that a string is non-empty and made only of digits (used before atoi).
 * Parameters: s - string.  Returns: 1 if all digits, else 0. */
int is_all_digits(const char *s)
{
    if (*s == '\0')
        return 0;
    for (; *s != '\0'; s++)
        if (*s < '0' || *s > '9')
            return 0;
    return 1;
}

/* Adds a word to the table, or increments its count if already present.
 * Parameters: words - 2D word table; counts - parallel counts; n - number of
 *             words in use (updated); w - lower-case word (< WORD_LEN chars).
 * Returns: 1 on success, 0 if the table is full and w is a new word. */
int add_word(char words[][WORD_LEN], int counts[], int *n, const char *w)
{
    int i;
    for (i = 0; i < *n; i++) {
        if (strcmp(words[i], w) == 0) {
            counts[i]++;
            return 1;
        }
    }
    if (*n >= MAX_WORDS)
        return 0;                          /* bounds check: table is full */
    strncpy(words[*n], w, WORD_LEN - 1);
    words[*n][WORD_LEN - 1] = '\0';
    counts[*n] = 1;
    (*n)++;
    return 1;
}

/* Insertion sort, highest count first. Stable: equal counts keep the order
 * in which the words first appeared. Rows are moved with memcpy.
 * Parameters: words, counts - parallel arrays; n - number of entries.
 * Returns: nothing. */
void sort_by_frequency(char words[][WORD_LEN], int counts[], int n)
{
    int i, j;
    char key_word[WORD_LEN];
    int key_count;

    for (i = 1; i < n; i++) {
        key_count = counts[i];
        memcpy(key_word, words[i], WORD_LEN);
        j = i - 1;
        while (j >= 0 && counts[j] < key_count) {
            counts[j + 1] = counts[j];
            memcpy(words[j + 1], words[j], WORD_LEN);
            j--;
        }
        counts[j + 1] = key_count;
        memcpy(words[j + 1], key_word, WORD_LEN);
    }
}

/* Prints the usage message to stderr.
 * Parameters: prog - program name (argv[0]).  Returns: nothing. */
void print_usage(const char *prog)
{
    fprintf(stderr,
            "Usage:\n"
            "  %s <file> -c               character, word and line counts\n"
            "  %s <file> -f <word>        lines containing <word> (with positions)\n"
            "  %s <file> -t <N>           the N most frequent words (1-%d)\n"
            "  %s <file> -r <old> <new>   replace a word and print to the screen\n"
            "  %s <file> -h               letter frequency histogram\n",
            prog, prog, prog, MAX_TOP, prog, prog);
}

/* -c : counts characters (bytes), words and lines, like wc.
 * Parameters: fp - open input file.  Returns: nothing. */
void cmd_count(FILE *fp)
{
    char buf[LINE_SIZE];
    long lines = 0, words = 0, chars = 0;
    int in_word = 0, any = 0;
    char last = '\n';
    size_t i, len;

    while (fgets(buf, sizeof(buf), fp) != NULL) {
        len = strlen(buf);
        chars += (long)len;
        for (i = 0; i < len; i++) {
            if (is_word_char(buf[i])) {
                if (!in_word) {            /* word starts here; state is kept */
                    in_word = 1;           /* across buffer boundaries        */
                    words++;
                }
            } else {
                in_word = 0;
            }
            if (buf[i] == '\n')
                lines++;
        }
        if (len > 0) {
            last = buf[len - 1];
            any = 1;
        }
    }
    if (any && last != '\n')
        lines++;                           /* last line without newline */

    printf("Lines: %ld Words: %ld Characters: %ld\n", lines, words, chars);
}

/* -f : prints every line that contains word (case-insensitive substring,
 * found with strstr) together with its line number and the 1-based
 * position(s), computed as (pointer returned by strstr) - (start of line).
 * Parameters: fp - open input file; word - text to search (non-empty).
 * Returns: nothing. */
void cmd_find(FILE *fp, const char *word)
{
    char line[LINE_SIZE], lower[LINE_SIZE], key[LINE_SIZE];
    long line_no = 0, offset = 0, matched = 0;
    int at_line_start = 1, ends, first;
    size_t len;
    const char *p;

    strncpy(key, word, LINE_SIZE - 1);
    key[LINE_SIZE - 1] = '\0';
    str_to_lower(key);

    while (fgets(line, sizeof(line), fp) != NULL) {
        len = strlen(line);
        if (at_line_start) {               /* a new logical line begins */
            line_no++;
            offset = 0;
        }
        ends = (len > 0 && line[len - 1] == '\n');
        if (ends)
            line[len - 1] = '\0';

        memcpy(lower, line, strlen(line) + 1);   /* same size, safe */
        str_to_lower(lower);

        p = strstr(lower, key);
        if (p != NULL) {
            matched++;
            printf("%5ld: %s\n       position(s):", line_no, line);
            first = 1;
            while (p != NULL) {
                printf("%s %ld", first ? "" : ",", offset + (long)(p - lower) + 1);
                first = 0;
                p = strstr(p + 1, key);
            }
            printf("\n");
        }
        at_line_start = ends;
        if (!ends)
            offset += (long)len;           /* long line continues in next chunk */
    }
    if (matched == 0)
        printf("'%s' not found.\n", word);
    else
        printf("-- %ld line(s) contain '%s' --\n", matched, word);
}

/* Moves the word collected in cur into the table.
 * Parameters: words, counts, n - word table; cur - collected characters;
 *             len - number of characters in cur (reset to 0).
 * Returns: 1 added, 0 table full, -1 there was no word. */
static int flush_word(char words[][WORD_LEN], int counts[], int *n,
                      char *cur, int *len)
{
    int r;
    if (*len == 0)
        return -1;
    cur[*len] = '\0';
    r = add_word(words, counts, n, cur);
    *len = 0;
    return r;
}

/* -t : prints the n most frequent words (case-insensitive).
 * Words longer than 31 characters are truncated to 31.
 * Parameters: fp - open input file; n - how many words to print (1..50).
 * Returns: nothing. */
void cmd_top(FILE *fp, int n)
{
    char words[MAX_WORDS][WORD_LEN];
    int counts[MAX_WORDS];
    int nwords = 0, len = 0, i;
    long dropped = 0;
    char cur[WORD_LEN];
    char buf[LINE_SIZE];
    size_t k, blen;

    while (fgets(buf, sizeof(buf), fp) != NULL) {
        blen = strlen(buf);
        for (k = 0; k < blen; k++) {
            if (is_word_char(buf[k])) {
                if (len < WORD_LEN - 1)
                    cur[len++] = to_lower(buf[k]);
            } else if (flush_word(words, counts, &nwords, cur, &len) == 0) {
                dropped++;
            }
        }
    }
    if (flush_word(words, counts, &nwords, cur, &len) == 0)
        dropped++;

    if (dropped > 0)
        fprintf(stderr, "Warning: word table is full (%d distinct words); "
                "%ld occurrence(s) of new words were ignored.\n",
                MAX_WORDS, dropped);
    if (nwords == 0) {
        printf("No words found.\n");
        return;
    }

    sort_by_frequency(words, counts, nwords);
    if (n > nwords)
        n = nwords;
    for (i = 0; i < n; i++)
        printf("%d. %s %d\n", i + 1, words[i], counts[i]);
}

/* Writes the collected word to stdout, replaced by neww if it equals oldw.
 * Parameters: cur, len - collected word (len reset to 0); oldw, neww - strings.
 * Returns: 1 if replaced, 0 otherwise. */
static int emit_word(char *cur, int *len, const char *oldw, const char *neww)
{
    int replaced = 0;
    if (*len == 0)
        return 0;
    cur[*len] = '\0';
    if (equals_nocase(cur, oldw)) {
        fputs(neww, stdout);
        replaced = 1;
    } else {
        fputs(cur, stdout);
    }
    *len = 0;
    return replaced;
}

/* -r : prints the file with every whole word equal to oldw (case-insensitive)
 * replaced by neww. oldw must be shorter than WORD_LEN. The file itself is not
 * modified. Words too long to match are copied through unchanged.
 * Parameters: fp - open input file; oldw, neww - strings.
 * Returns: nothing. */
void cmd_replace(FILE *fp, const char *oldw, const char *neww)
{
    char buf[LINE_SIZE], cur[WORD_LEN];
    int len = 0, passthrough = 0;
    long replaced = 0;
    size_t i, blen;
    char c;

    while (fgets(buf, sizeof(buf), fp) != NULL) {
        blen = strlen(buf);
        for (i = 0; i < blen; i++) {
            c = buf[i];
            if (is_word_char(c)) {
                if (passthrough) {
                    putchar(c);
                } else if (len < WORD_LEN - 1) {
                    cur[len++] = c;
                } else {                    /* too long to equal oldw */
                    cur[len] = '\0';
                    fputs(cur, stdout);
                    len = 0;
                    passthrough = 1;
                    putchar(c);
                }
            } else {
                replaced += emit_word(cur, &len, oldw, neww);
                passthrough = 0;
                putchar(c);
            }
        }
    }
    replaced += emit_word(cur, &len, oldw, neww);
    fprintf(stderr, "[%ld replacement(s)]\n", replaced);
}

/* -h : horizontal histogram of letter frequencies (a-z, case-insensitive).
 * Bars are scaled so the longest has at most BAR_WIDTH stars. Each output
 * line is built in a char array with sprintf (maximum length is well below
 * the 128-byte buffer).
 * Parameters: fp - open input file.  Returns: nothing. */
void cmd_histogram(FILE *fp)
{
    long counts[26] = {0};
    long max = 0;
    char buf[LINE_SIZE], line[128], c;
    size_t k, blen;
    int i, j, n, stars;

    while (fgets(buf, sizeof(buf), fp) != NULL) {
        blen = strlen(buf);
        for (k = 0; k < blen; k++) {
            c = to_lower(buf[k]);
            if (c >= 'a' && c <= 'z')
                counts[c - 'a']++;
        }
    }
    for (i = 0; i < 26; i++)
        if (counts[i] > max)
            max = counts[i];
    if (max == 0) {
        printf("No letters found.\n");
        return;
    }

    for (i = 0; i < 26; i++) {
        stars = (int)(counts[i] * BAR_WIDTH / max);
        if (counts[i] > 0 && stars == 0)
            stars = 1;                     /* show at least one star */
        n = sprintf(line, "%c | ", 'a' + i);
        for (j = 0; j < stars; j++)
            line[n++] = '*';
        sprintf(line + n, " %ld", counts[i]);
        puts(line);
    }
}
