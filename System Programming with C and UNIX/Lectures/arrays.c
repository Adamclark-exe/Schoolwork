/* arrays.c - Demonstrate arrays
 * Author: Andrew Holland
*/

#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>

#define BUFFER_SIZE 256

#define ARRAY_SIZE 10 // define a special gloabal variable (more on this later)
// The point is to remove "magic numbers" which are numbers only the programmer inherently understands
// If we assign two variables the number '10', are they intrinsicly linked? Using define vars helps clarify this
//the # denotes a pre-profcessing macro, which runs at compile (think of it as a read-only global variable)

void main(){
	// Define a new array; type, name[elements]
    //this one is 10 integer elements (allocation of memory, not assignment of contents)
	int arr[ARRAY_SIZE];
    // the define above is referenced at compile, allowing for adaptability

	// Assign values
	for (int x = 0; x < 10; ++x){
		arr[x] = x;
	}

	// Print values
	for (int x = 0; x < ARRAY_SIZE; ++x){
		printf("arr[%d]: %d\n", x, x);
	}

	// Assignment at definition
	puts("\nCompile Time Assignments");
	// Automatically assigns size based on elements provided
	int arr2[] = {0,1,2,3,4,5,6,7,8,9};
	for (int x = 0; x < ARRAY_SIZE; ++x){
		printf("arr2[%d]: %d\n", x,x);
	}

	// Sizeof / Number of elements
    //sozeof() retunrs size_t
    //size_t is unsigned
	puts("\nSize of Arrays");
	printf("sizeof(arr):%lu\n", sizeof(arr) / sizeof(arr[0]));
	printf("sizeof(arr2):%lu\n", sizeof(arr2) / sizeof(arr2[0]));
	int arr3[] = {42, 120, 313};
	printf("sizeof(arr3):%lu\n", sizeof(arr3) / sizeof(arr3[0]));
    //Data type matters, 10 ints is not the same amount of memory as 10 doubles

    //Strings
}