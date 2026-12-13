/* main.cpp - Project 4: startup and shutdown */
#include <cstdio>
#include "student.h"
#include "menu.h"

/* Program entry. Preloads the initializer-list students, then replaces them
 * with the saved file if one exists and is valid.
 * Returns: 0. */
int main(void)
{
    Course course = {};
    int rc;

    initCourse(&course, "COMP205");
    preloadStudents(&course);              /* structure initializer lists */

    rc = loadCourse(&course, DATA_FILE);
    if (rc == 0)
        printf("Loaded %d students from %s.\n", course.count, DATA_FILE);
    else if (rc == -2)
        printf("Warning: %s is damaged; using the %d preloaded students.\n",
               DATA_FILE, course.count);
    else
        printf("No saved file yet; using the %d preloaded students.\n", course.count);

    runMenu(&course);
    return 0;
}
