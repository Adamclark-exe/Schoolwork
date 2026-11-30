#include <stdio.h>
#include <string.h>
#include "courses.h"

// Function to create a new course
void create_course(Course *course) {
    printf("Enter course name: ");
    fgets(course->name, MAX_NAME_LENGTH, stdin);
    course->name[strcspn(course->name, "\n")] = 0; // Remove newline

    printf("Enter department: ");
    fgets(course->department, MAX_DEPT_LENGTH, stdin);
    course->department[strcspn(course->department, "\n")] = 0; // Remove newline

    printf("Enter course code: ");
    fgets(course->code, MAX_NAME_LENGTH, stdin);
    course->code[strcspn(course->code, "\n")] = 0; // Remove newline

    printf("Enter total seats: ");
    scanf("%d", &course->totalSeats);
    course->freeSeats = course->totalSeats;
    course->occupiedSeats = 0;
    getchar(); // Clear newline character from input buffer

    course->prerequisite = NULL; // No prerequisite initially
}

// Function to reserve a seat in the course
void reserve_seat(Course *course) {

}

// Function to drop a class (free a seat)
void drop_class(Course *course) {

}

// Function to display course details
void display_course(const Course *course) {
    printf("Course Name: %s\n", course->name);
    printf("Department: %s\n", course->department);
    printf("Course Code: %s\n", course->code);
    printf("Total Seats: %d\n", course->totalSeats);
    printf("Free Seats: %d\n", course->freeSeats);
    printf("Occupied Seats: %d\n", course->occupiedSeats);
    if (course->prerequisite) {
        printf("Prerequisite: %s\n", course->prerequisite->name);
    } else {
        printf("Prerequisite: None\n");
    }
}

