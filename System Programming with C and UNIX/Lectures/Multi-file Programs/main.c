#include <stdio.h>
#include "utilities.h"
#include "courses.h"


// gcc -o course_manager main.c courses.c utilities.c
int main() {
    Course course;
    int choice;

    while (1) {
        display_menu();
        scanf("%d", &choice);
        clear_input_buffer(); // Clear buffer before next input

        switch (choice) {
            case 1:
                create_course(&course);
                break;
            case 2:
                reserve_seat(&course);
                break;
            case 3:
                drop_class(&course);
                break;
            case 4:
                printf("course_count:%d\n", course_count);
                display_course(&course);
                break;
            case 5:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }

    return 0;
}

