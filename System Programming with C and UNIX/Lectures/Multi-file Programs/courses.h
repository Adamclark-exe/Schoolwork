#ifndef COURSES_H
#define COURSES_H

#define MAX_NAME_LENGTH 100
#define MAX_DEPT_LENGTH 50

// Struct definition for a Course
typedef struct Course {
    char name[MAX_NAME_LENGTH];
    char department[MAX_DEPT_LENGTH];
    char code[MAX_NAME_LENGTH];
    int totalSeats;
    int freeSeats;
    int occupiedSeats;
    struct Course *prerequisite; // Self-referential pointer for prerequisites
} Course;

// Function declarations
void create_course(Course *course);
void reserve_seat(Course *course);
void drop_class(Course *course);
void display_course(const Course *course);

//Global variables
int course_count();

#endif // COURSES_H

