/* menu.cpp - Project 4: menu, input validation and the menu functions */
#include <cstdio>
#include <cstring>
#include "student.h"
#include "menu.h"

/* ------------------------------ input helpers ------------------------------ */

/* Discards the rest of the current input line.  Returns: nothing. */
static void clearLine(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/* Asks for an int until scanf succeeds.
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

/* Asks for a number in [lo, hi] until it is valid.
 * Parameters: prompt - text; lo, hi - limits; out - result.
 * Returns: 1 ok, 0 on EOF. */
static int readFloatRange(const char *prompt, float lo, float hi, float *out)
{
    int r;
    for (;;) {
        printf("%s", prompt);
        r = scanf("%f", out);
        if (r == EOF) return 0;
        if (r == 1 && *out >= lo && *out <= hi) { clearLine(); return 1; }
        printf("  Please enter a number between %.0f and %.0f.\n", lo, hi);
        clearLine();
    }
}

/* Reads a line of text with fgets (size-checked).
 * Parameters: prompt - text; buf - destination; size - its size;
 *             allowEmpty - 1 if an empty line is accepted.
 * Returns: 1 ok, 0 on EOF. */
static int readText(const char *prompt, char *buf, size_t size, int allowEmpty)
{
    size_t len;
    for (;;) {
        printf("%s", prompt);
        if (fgets(buf, (int)size, stdin) == NULL)
            return 0;
        len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') {
            buf[--len] = '\0';
        } else if (!feof(stdin)) {          /* line did not fit in the buffer */
            clearLine();
            printf("  Too long (at most %d characters).\n", (int)size - 1);
            continue;
        }
        if (len == 0 && !allowEmpty) {
            printf("  This cannot be empty.\n");
            continue;
        }
        return 1;
    }
}

/* Reads a valid date (day, month, year).
 * Parameters: d - result.  Returns: 1 ok, 0 on EOF. */
static int readDate(Date *d)
{
    for (;;) {
        if (!readInt("  Day: ", &d->day) || !readInt("  Month: ", &d->month)
            || !readInt("  Year: ", &d->year))
            return 0;
        if (isValidDate(*d))
            return 1;
        printf("  Invalid date, please enter it again.\n");
    }
}

/* Asks for an id and finds the student.
 * Parameters: c - course; idx - receives the index.
 * Returns: 1 found, 0 not found or EOF (a message is printed). */
static int askForStudent(const Course *c, int *idx)
{
    int id;
    if (!readInt("Student ID: ", &id))
        return 0;
    *idx = findIndexById(c, id);
    if (*idx < 0) {
        printf("No student with ID %d.\n", id);
        return 0;
    }
    return 1;
}

/* ------------------------------ menu functions ----------------------------- */

/* Menu 1: adds a student (id must be unique, capacity is checked).
 * Parameters: c - course.  Returns: nothing. */
static void menuAdd(Course *c)
{
    Student s = {};
    int id, status;

    if (c->count >= MAX_STUDENTS) {
        printf("Capacity is full (%d students). Delete someone first.\n", MAX_STUDENTS);
        return;
    }
    do {
        if (!readInt("ID (positive number): ", &id)) return;
        if (id <= 0) printf("  The ID must be positive.\n");
    } while (id <= 0);
    if (findIndexById(c, id) >= 0) {
        printf("A student with ID %d already exists.\n", id);
        return;
    }
    s.id = id;
    if (!readText("Name: ", s.name, sizeof(s.name), 0)) return;
    if (!readText("Surname: ", s.surname, sizeof(s.surname), 0)) return;
    printf("Birth date:\n");
    if (!readDate(&s.birth)) return;

    status = addStudent(c, s);
    if (status == ADD_OK)
        printf("Student added (%d students now).\n", c->count);
    else if (status == ADD_FULL)
        printf("Capacity is full.\n");
    else
        printf("Duplicate ID, nothing added.\n");
}

/* Menu 2: deletes a student or updates name, surname or birth date.
 * Parameters: c - course.  Returns: nothing. */
static void menuDeleteUpdate(Course *c)
{
    int idx, choice;
    char text[NAME_LEN];

    if (!askForStudent(c, &idx)) return;
    printTableHeader();
    printStudent(c->list[idx]);
    if (!readInt("1) Delete  2) Update name  3) Update surname  4) Update birth date  0) Cancel: ", &choice))
        return;
    switch (choice) {
    case 1:
        deleteStudent(c, c->list[idx].id);
        printf("Student deleted (%d left).\n", c->count);
        break;
    case 2:
        if (!readText("New name: ", text, sizeof(text), 0)) return;
        copyString(c->list[idx].name, NAME_LEN, text);
        printf("Updated.\n");
        break;
    case 3:
        if (!readText("New surname: ", text, sizeof(text), 0)) return;
        copyString(c->list[idx].surname, NAME_LEN, text);
        printf("Updated.\n");
        break;
    case 4:
        if (!readDate(&c->list[idx].birth)) return;
        printf("Updated.\n");
        break;
    case 0:
        break;
    default:
        printf("Unknown option.\n");
    }
}

/* Menu 3: enters the five grades of a student; average and letter are computed.
 * Parameters: c - course.  Returns: nothing. */
static void menuGrades(Course *c)
{
    static const char *const labels[GRADE_COUNT] =
        {"Midterm 1", "Midterm 2", "Homework 1", "Homework 2", "Final"};
    float g[GRADE_COUNT];
    char prompt[40];
    int idx, i;

    if (!askForStudent(c, &idx)) return;
    printf("Grades for %s %s (0-100):\n", c->list[idx].name, c->list[idx].surname);
    for (i = 0; i < GRADE_COUNT; i++) {
        sprintf(prompt, "  %-10s: ", labels[i]);
        if (!readFloatRange(prompt, 0.0f, 100.0f, &g[i])) return;
    }
    updateGrades(&c->list[idx], g);       /* by address: it modifies the record */
    printTableHeader();
    printStudent(c->list[idx]);
}

/* Menu 4: lists students sorted by surname or by average. The sort works on a
 * copy of the course so the stored order is not changed.
 * Parameters: c - course.  Returns: nothing. */
static void menuList(const Course *c)
{
    Course tmp;
    int choice, i;

    if (c->count == 0) {
        printf("No students.\n");
        return;
    }
    if (!readInt("Sort by 1) surname  2) average (highest first): ", &choice)) return;
    if (choice != 1 && choice != 2) {
        printf("Unknown option.\n");
        return;
    }
    tmp = *c;                              /* copy the whole course with = */
    if (choice == 1)
        sortBySurname(tmp.list, tmp.count);
    else
        sortByAverage(tmp.list, tmp.count);
    printTableHeader();
    for (i = 0; i < tmp.count; i++)
        printStudent(tmp.list[i]);
}

/* Menu 7: saves to or loads from the data file.
 * Parameters: c - course.  Returns: nothing. */
static void menuSaveLoad(Course *c)
{
    int choice, rc;
    if (!readInt("1) Save to " DATA_FILE "  2) Load from " DATA_FILE ": ", &choice)) return;
    if (choice == 1) {
        if (saveCourse(c, DATA_FILE) == 0)
            printf("Saved %d students to %s.\n", c->count, DATA_FILE);
        else
            printf("Error: could not write %s.\n", DATA_FILE);
    } else if (choice == 2) {
        rc = loadCourse(c, DATA_FILE);
        if (rc == 0)
            printf("Loaded %d students from %s.\n", c->count, DATA_FILE);
        else if (rc == -1)
            printf("Error: %s does not exist yet (save first).\n", DATA_FILE);
        else
            printf("Error: %s is damaged; current data was kept.\n", DATA_FILE);
    } else {
        printf("Unknown option.\n");
    }
}

/* Main menu loop (do...while + switch). The course is saved on exit.
 * Parameters: c - course.  Returns: nothing. */
void runMenu(Course *c)
{
    int choice;

    do {
        printf("\n===== %s Student Records (%d students) =====\n"
               "1. Add a student\n"
               "2. Delete / update a student\n"
               "3. Enter grades\n"
               "4. List students (sorted)\n"
               "5. Statistics\n"
               "6. Youngest and oldest student\n"
               "7. Save to / load from file\n"
               "8. Structure copy test (= vs memcpy, sizeof)\n"
               "0. Save and exit\n", c->code, c->count);
        if (!readInt("Choice: ", &choice))
            break;
        switch (choice) {
        case 1: menuAdd(c);            break;
        case 2: menuDeleteUpdate(c);   break;
        case 3: menuGrades(c);         break;
        case 4: menuList(c);           break;
        case 5: printStatistics(c);    break;
        case 6: printYoungestOldest(c); break;
        case 7: menuSaveLoad(c);       break;
        case 8: structCopyTest();      break;
        case 0: break;
        default: printf("Unknown option, try again.\n");
        }
    } while (choice != 0);

    if (saveCourse(c, DATA_FILE) == 0)
        printf("Saved %d students to %s. Goodbye!\n", c->count, DATA_FILE);
    else
        printf("Warning: could not save %s.\n", DATA_FILE);
}
