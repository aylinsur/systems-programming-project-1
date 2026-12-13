/* student.cpp - Project 4: data handling for students and the course */
#include <cstdio>
#include <cstring>
#include <cmath>
#include "student.h"

/* Grade weights: midterm1 20%, midterm2 20%, homework1 10%, homework2 10%, final 40% */
static const float WEIGHTS[GRADE_COUNT] = {0.20f, 0.20f, 0.10f, 0.10f, 0.40f};

/* Letter grades: a student gets the first letter whose minimum is <= average.
 * (Common 100-point scale; change these two tables to use another scale.) */
static const float LETTER_MIN[LETTER_KINDS] = {90, 85, 80, 75, 70, 65, 60, 50, 0};
static const char *const LETTER_NAME[LETTER_KINDS] =
    {"AA", "BA", "BB", "CB", "CC", "DC", "DD", "FD", "FF"};

/* Copies src into dst without overflowing it (always '\0'-terminated).
 * Parameters: dst - destination; size - its size in bytes; src - source string.
 * Returns: nothing. */
void copyString(char *dst, size_t size, const char *src)
{
    if (size == 0)
        return;
    strncpy(dst, src, size - 1);
    dst[size - 1] = '\0';
}

/* Checks a calendar date (year 1900..2100, leap years handled).
 * Parameters: d - date.  Returns: 1 if valid, else 0. */
int isValidDate(Date d)
{
    static const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay;
    if (d.year < 1900 || d.year > 2100 || d.month < 1 || d.month > 12)
        return 0;
    maxDay = days[d.month - 1];
    if (d.month == 2 && ((d.year % 4 == 0 && d.year % 100 != 0) || d.year % 400 == 0))
        maxDay = 29;
    return d.day >= 1 && d.day <= maxDay;
}

/* Compares two dates.
 * Parameters: a, b - dates (passed by value).
 * Returns: negative if a is earlier than b, 0 if equal, positive if later. */
int compareDates(Date a, Date b)
{
    if (a.year != b.year)
        return a.year - b.year;
    if (a.month != b.month)
        return a.month - b.month;
    return a.day - b.day;
}

/* Tells whether grades have been entered (letter is not empty).
 * Parameters: s - student.  Returns: 1 if graded, else 0. */
int isGraded(const Student *s)
{
    return s->letter[0] != '\0';
}

/* Weighted average of the five grades.
 * Parameters: grades - midterm1, midterm2, hw1, hw2, final.
 * Returns: weighted average (0..100). */
float computeAverage(const float grades[GRADE_COUNT])
{
    float sum = 0.0f;
    int i;
    for (i = 0; i < GRADE_COUNT; i++)
        sum += grades[i] * WEIGHTS[i];
    return sum;
}

/* Converts an average into a letter grade.
 * Parameters: average - 0..100; letter - output array (2 chars + '\0').
 * Returns: nothing. */
void gradeToLetter(float average, char letter[LETTER_LEN])
{
    int i;
    for (i = 0; i < LETTER_KINDS; i++) {
        if (average >= LETTER_MIN[i]) {
            copyString(letter, LETTER_LEN, LETTER_NAME[i]);
            return;
        }
    }
    copyString(letter, LETTER_LEN, "FF");
}

/* Stores new grades in a student and recomputes average and letter.
 * Takes the student BY ADDRESS because it modifies it.
 * Parameters: s - student to change; grades - the five new grades.
 * Returns: nothing. */
void updateGrades(Student *s, const float grades[GRADE_COUNT])
{
    int i;
    for (i = 0; i < GRADE_COUNT; i++)
        s->grades[i] = grades[i];
    /* round to 2 decimals so that e.g. 89.999998 does not become BA instead of AA */
    s->average = (float)std::floor(computeAverage(s->grades) * 100.0f + 0.5f) / 100.0f;
    gradeToLetter(s->average, s->letter);
}

/* Name of the i-th letter grade (0 = AA ... 8 = FF).
 * Parameters: index.  Returns: the letter string. */
const char *letterName(int index)
{
    return LETTER_NAME[index];
}

/* Empties a course and sets its code.
 * Parameters: c - course; code - e.g. "COMP205".  Returns: nothing. */
void initCourse(Course *c, const char *code)
{
    c->count = 0;
    copyString(c->code, CODE_LEN, code);
}

/* Preloads four students with structure initializer lists (the last has no
 * grades yet). Grades are processed with updateGrades.
 * Parameters: c - course.  Returns: nothing. */
void preloadStudents(Course *c)
{
    Student s1 = {101, "Ali",    "Yilmaz", {15, 3, 2003},  {70.0f, 80.0f, 65.0f, 90.0f, 75.0f}, 0.0f, ""};
    Student s2 = {102, "Ayse",   "Kaya",   {2, 11, 2002},  {95.0f, 88.0f, 100.0f, 92.0f, 90.0f}, 0.0f, ""};
    Student s3 = {103, "Mehmet", "Demir",  {28, 7, 2004},  {45.0f, 55.0f, 60.0f, 50.0f, 52.0f}, 0.0f, ""};
    Student s4 = {104, "Zeynep", "Celik",  {9, 1, 2003},   {0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, 0.0f, ""};

    updateGrades(&s1, s1.grades);
    updateGrades(&s2, s2.grades);
    updateGrades(&s3, s3.grades);
    /* s4 stays ungraded */
    addStudent(c, s1);
    addStudent(c, s2);
    addStudent(c, s3);
    addStudent(c, s4);
}

/* Searches a student by id.
 * Parameters: c - course; id - student id.
 * Returns: index in c->list, or -1 if not found. */
int findIndexById(const Course *c, int id)
{
    int i;
    for (i = 0; i < c->count; i++)
        if (c->list[i].id == id)
            return i;
    return -1;
}

/* Adds a student (copied into the array with =).
 * Parameters: c - course; s - student (by value, it is stored as a copy).
 * Returns: ADD_OK, ADD_FULL (capacity reached) or ADD_DUPLICATE (id exists). */
int addStudent(Course *c, Student s)
{
    if (c->count >= MAX_STUDENTS)
        return ADD_FULL;
    if (findIndexById(c, s.id) >= 0)
        return ADD_DUPLICATE;
    c->list[c->count] = s;
    c->count++;
    return ADD_OK;
}

/* Deletes the student with the given id; later students shift down by one.
 * Parameters: c - course; id - student id.
 * Returns: 0 if deleted, -1 if not found. */
int deleteStudent(Course *c, int id)
{
    int i, idx = findIndexById(c, id);
    if (idx < 0)
        return -1;
    for (i = idx; i < c->count - 1; i++)
        c->list[i] = c->list[i + 1];
    c->count--;
    return 0;
}

/* Prints the table header used by printStudent.  Returns: nothing. */
void printTableHeader(void)
{
    printf("%-5s %-12s %-14s %-10s %6s%6s%6s%6s%6s%8s  %s\n",
           "ID", "Name", "Surname", "Birth", "Mid1", "Mid2", "HW1", "HW2",
           "Final", "Avg", "Ltr");
    printf("---------------------------------------------------------------"
           "-------------------------\n");
}

/* Prints one student as a table row. Takes the structure BY VALUE: it only
 * reads, and a by-value copy guarantees the caller's record cannot change.
 * Parameters: s - student.  Returns: nothing. */
void printStudent(Student s)
{
    int j;
    printf("%-5d %-12.12s %-14.14s %02d.%02d.%04d ", s.id, s.name, s.surname,
           s.birth.day, s.birth.month, s.birth.year);
    if (isGraded(&s)) {
        for (j = 0; j < GRADE_COUNT; j++)
            printf("%6.1f", s.grades[j]);
        printf("%8.2f  %-3s\n", s.average, s.letter);
    } else {
        for (j = 0; j < GRADE_COUNT; j++)
            printf("%6s", "-");
        printf("%8s  %-3s\n", "-", "-");
    }
}

/* Swaps two students using structure assignment (=).
 * Parameters: a, b - addresses of the students.  Returns: nothing. */
void swapStudents(Student *a, Student *b)
{
    Student tmp = *a;
    *a = *b;
    *b = tmp;
}

/* Selection sort by surname (then name), A to Z.
 * Parameters: list - array of students; n - number of students.
 * Returns: nothing. */
void sortBySurname(Student list[], int n)
{
    int i, j, best, cmp;
    for (i = 0; i < n - 1; i++) {
        best = i;
        for (j = i + 1; j < n; j++) {
            cmp = strcmp(list[j].surname, list[best].surname);
            if (cmp < 0 || (cmp == 0 && strcmp(list[j].name, list[best].name) < 0))
                best = j;
        }
        if (best != i)
            swapStudents(&list[i], &list[best]);
    }
}

/* Selection sort by average, highest first.
 * Parameters: list - array of students; n - number of students.
 * Returns: nothing. */
void sortByAverage(Student list[], int n)
{
    int i, j, best;
    for (i = 0; i < n - 1; i++) {
        best = i;
        for (j = i + 1; j < n; j++)
            if (list[j].average > list[best].average)
                best = j;
        if (best != i)
            swapStudents(&list[i], &list[best]);
    }
}

/* Prints class statistics over the students that have grades: class average,
 * highest, lowest, standard deviation (population) and letter distribution.
 * Parameters: c - course.  Returns: nothing. */
void printStatistics(const Course *c)
{
    int i, k, graded = 0, hi = -1, lo = -1, counts[LETTER_KINDS] = {0};
    double sum = 0.0, mean, var = 0.0;

    for (i = 0; i < c->count; i++) {
        if (!isGraded(&c->list[i]))
            continue;
        graded++;
        sum += c->list[i].average;
        if (hi < 0 || c->list[i].average > c->list[hi].average) hi = i;
        if (lo < 0 || c->list[i].average < c->list[lo].average) lo = i;
        for (k = 0; k < LETTER_KINDS; k++)
            if (strcmp(c->list[i].letter, LETTER_NAME[k]) == 0)
                counts[k]++;
    }
    if (graded == 0) {
        printf("No student has grades yet.\n");
        return;
    }
    mean = sum / graded;
    for (i = 0; i < c->count; i++)
        if (isGraded(&c->list[i]))
            var += (c->list[i].average - mean) * (c->list[i].average - mean);

    printf("Students with grades : %d of %d\n", graded, c->count);
    printf("Class average        : %.2f\n", mean);
    printf("Highest              : %.2f (%s %s)\n", c->list[hi].average, c->list[hi].name, c->list[hi].surname);
    printf("Lowest               : %.2f (%s %s)\n", c->list[lo].average, c->list[lo].name, c->list[lo].surname);
    printf("Standard deviation   : %.2f\n", std::sqrt(var / graded));
    printf("Letter distribution  :");
    for (k = 0; k < LETTER_KINDS; k++)
        printf(" %s:%d", LETTER_NAME[k], counts[k]);
    printf("\n");
}

/* Prints the youngest (latest birth date) and oldest (earliest) student.
 * Parameters: c - course.  Returns: nothing. */
void printYoungestOldest(const Course *c)
{
    int i, young = 0, old = 0;
    if (c->count == 0) {
        printf("No students.\n");
        return;
    }
    for (i = 1; i < c->count; i++) {
        if (compareDates(c->list[i].birth, c->list[young].birth) > 0) young = i;
        if (compareDates(c->list[i].birth, c->list[old].birth) < 0) old = i;
    }
    printTableHeader();
    printf("Youngest:\n");
    printStudent(c->list[young]);
    printf("Oldest:\n");
    printStudent(c->list[old]);
}

/* Saves the course as text. Format: "CODE count", then per student: id, name,
 * surname (one per line), "day month year", five grades, "average letter"
 * ("-" means no letter).
 * Parameters: c - course; path - file name.
 * Returns: 0 on success, -1 on error. */
int saveCourse(const Course *c, const char *path)
{
    FILE *fp = fopen(path, "w");
    int i, j;
    if (fp == NULL)
        return -1;
    fprintf(fp, "%s %d\n", c->code, c->count);
    for (i = 0; i < c->count; i++) {
        const Student *s = &c->list[i];
        fprintf(fp, "%d\n%s\n%s\n%d %d %d\n", s->id, s->name, s->surname,
                s->birth.day, s->birth.month, s->birth.year);
        for (j = 0; j < GRADE_COUNT; j++)
            fprintf(fp, "%.2f ", s->grades[j]);
        fprintf(fp, "\n%.2f %s\n", s->average, s->letter[0] ? s->letter : "-");
    }
    if (fclose(fp) != 0)
        return -1;
    return 0;
}

/* Reads and validates one student record from the file.
 * Parameters: fp - open file; s - where to store it.
 * Returns: 1 if the record is complete and valid, else 0. */
static int readStudent(FILE *fp, Student *s)
{
    char letter[8];
    int j;
    if (fscanf(fp, "%d", &s->id) != 1 || s->id <= 0)
        return 0;
    if (fscanf(fp, " %39[^\n]", s->name) != 1)
        return 0;
    if (fscanf(fp, " %39[^\n]", s->surname) != 1)
        return 0;
    if (fscanf(fp, "%d %d %d", &s->birth.day, &s->birth.month, &s->birth.year) != 3
        || !isValidDate(s->birth))
        return 0;
    for (j = 0; j < GRADE_COUNT; j++)
        if (fscanf(fp, "%f", &s->grades[j]) != 1 || s->grades[j] < 0.0f || s->grades[j] > 100.0f)
            return 0;
    if (fscanf(fp, "%f %2s", &s->average, letter) != 2)
        return 0;
    if (strcmp(letter, "-") == 0)
        s->letter[0] = '\0';
    else
        copyString(s->letter, LETTER_LEN, letter);
    return 1;
}

/* Loads a course from a text file written by saveCourse. The data is read into
 * a temporary Course first, so a damaged file never destroys the current data.
 * Parameters: c - course to replace; path - file name.
 * Returns: 0 on success, -1 if the file cannot be opened, -2 if it is damaged. */
int loadCourse(Course *c, const char *path)
{
    FILE *fp = fopen(path, "r");
    Course tmp = {};
    int i, k, n;

    if (fp == NULL)
        return -1;
    if (fscanf(fp, "%9s %d", tmp.code, &n) != 2 || n < 0 || n > MAX_STUDENTS) {
        fclose(fp);
        return -2;
    }
    for (i = 0; i < n; i++) {
        if (!readStudent(fp, &tmp.list[i])) {
            fclose(fp);
            return -2;
        }
        for (k = 0; k < i; k++) {
            if (tmp.list[k].id == tmp.list[i].id) {   /* duplicate id */
                fclose(fp);
                return -2;
            }
        }
    }
    tmp.count = n;
    fclose(fp);
    *c = tmp;                              /* whole-structure assignment */
    return 0;
}

/* Field-by-field comparison of two students.
 * Parameters: a, b - students.  Returns: 1 if all fields are equal, else 0. */
int sameStudent(const Student *a, const Student *b)
{
    int j;
    if (a->id != b->id || strcmp(a->name, b->name) != 0
        || strcmp(a->surname, b->surname) != 0
        || compareDates(a->birth, b->birth) != 0
        || a->average != b->average || strcmp(a->letter, b->letter) != 0)
        return 0;
    for (j = 0; j < GRADE_COUNT; j++)
        if (a->grades[j] != b->grades[j])
            return 0;
    return 1;
}

/* Copies a Student with = and with memcpy, shows the results are identical and
 * independent of the original, and prints the structure sizes.
 * Parameters: none.  Returns: nothing. */
void structCopyTest(void)
{
    Student original = {201, "Test", "Person", {1, 2, 2000}, {80.0f, 70.0f, 90.0f, 60.0f, 85.0f}, 0.0f, ""};
    Student viaAssign, viaMemcpy;

    updateGrades(&original, original.grades);
    viaAssign = original;                              /* copy with =      */
    memcpy(&viaMemcpy, &original, sizeof(Student));    /* copy with memcpy */

    printf("Copy with  = : %s\n", sameStudent(&original, &viaAssign) ? "identical" : "DIFFERENT");
    printf("Copy with memcpy: %s\n", sameStudent(&original, &viaMemcpy) ? "identical" : "DIFFERENT");
    printf("= and memcpy give the same result: %s\n",
           sameStudent(&viaAssign, &viaMemcpy) ? "yes" : "no");

    copyString(viaAssign.name, NAME_LEN, "Changed");
    printf("After changing the copy's name to \"%s\", the original is still \"%s\"\n"
           "  (the char arrays inside the struct were copied too, not shared).\n",
           viaAssign.name, original.name);

    printf("sizeof(Date)    = %zu bytes\n", sizeof(Date));
    printf("sizeof(Student) = %zu bytes\n", sizeof(Student));
    printf("sizeof(Course)  = %zu bytes (%d students)\n", sizeof(Course), MAX_STUDENTS);
}
