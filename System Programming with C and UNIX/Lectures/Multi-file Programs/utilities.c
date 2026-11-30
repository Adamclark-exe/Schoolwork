#include <stdio.h>
#include "utilities.h"

// Function to clear the input buffer
void clear_input_buffer() {
    while (getchar() != '\n'); // Clear until newline
}

// Function to display the main menu
void display_menu() {
    printf("\n=== Course Management Menu ===\n");
    printf("1. Create Course\n");
    printf("2. Reserve Seat\n");
    printf("3. Drop Class\n");
    printf("4. Display Course\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
}

