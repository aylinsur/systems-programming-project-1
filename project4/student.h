/* student.h - Project 4: Student Records and Grading System
 * Data structures, constants and prototypes (definitions in student.cpp). */
#ifndef STUDENT_H
#define STUDENT_H

#include <cstddef>

#define MAX_STUDENTS 100
#define NAME_LEN     40
#define CODE_LEN     10
#define LETTER_LEN   3
#define GRADE_COUNT  5      /* 2 midterms, 2 homeworks, 1 final */
#define LETTER_KINDS 9      /* AA BA BB CB CC DC DD FD FF       */
#define DATA_FILE    "students.txt"

/* return codes of addStudent */
#define ADD_OK         0
#define ADD_FULL      -1
#define ADD_DUPLICATE -2

typedef struct { int day, month, year; } Date;

typedef struct {
    int id;
    char name[NAME_LEN];
    char surname[NAME_LEN];
    Date birth;                    /* nested structure                   */
    float grades[GRADE_COUNT];     /* structure containing an array      */
    float average;
    char letter[LETTER_LEN];       /* "" until grades are entered        */
} Student;

typedef struct {
    char code[CODE_LEN];           /* "COMP205"                          */
    Student list[MAX_STUDENTS];    /* array of structures                */
    int count;
} Course;

/* ---- helpers ---- */
void copyString(char *dst, size_t size, const char *src);
int  isValidDate(Date d);
int  compareDates(Date a, Date b);          /* <0, 0, >0 */
int  isGraded(const Student *s);

/* ---- grading ---- */
float computeAverage(const float grades[GRADE_COUNT]);
void  gradeToLetter(float average, char letter[LETTER_LEN]);
void  updateGrades(Student *s, const float grades[GRADE_COUNT]);
const char *letterName(int index);

/* ---- course operations ---- */
void initCourse(Course *c, const char *code);
void preloadStudents(Course *c);
int  findIndexById(const Course *c, int id);
int  addStudent(Course *c, Student s);
int  deleteStudent(Course *c, int id);

/* ---- display, sorting, statistics ---- */
void printTableHeader(void);
void printStudent(Student s);               /* read-only: by value */
void swapStudents(Student *a, Student *b);
void sortBySurname(Student list[], int n);
void sortByAverage(Student list[], int n);  /* highest first */
void printStatistics(const Course *c);
void printYoungestOldest(const Course *c);

/* ---- files ---- */
int saveCourse(const Course *c, const char *path);  /* 0 ok, -1 error        */
int loadCourse(Course *c, const char *path);        /* 0 ok, -1 no file, -2 bad */

/* ---- struct copy test ---- */
int  sameStudent(const Student *a, const Student *b);
void structCopyTest(void);

#endif
