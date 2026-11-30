/* main.c - demonstrate multi-file programs
*/
#include <stdio.h> // this imported another file with functions
// Where is stdio.h located? The system install location
// #include <second.c> // This looks for second.c in system install
#include "utility.h" // This looks for second.c locally
// After compile ... myadd(int,int), etc

#define SIZE 52

extern int glbl;

void main(){
	printf("glbl:%d\n", glbl);
	#ifdef DEBUG // If DEBUG is defined
		puts("Debug mode activated!");
	#else
		puts("Debug not activated :(");
	#endif // Ends the pre-processing if statement

	int arr[SIZE]; // the macro AT compile time changes this IN-LINE
	int ar2[52]; // difference? 
	int a = 5, b = 7;
	// You can put pre-processing anywhere you want!
	if (a == 5) {
		#ifndef DEBUG
		#define DEBUG 0
		//#undef DEBUG // Unset Definition (undefine) DEBUG
		#endif
		;
	}

	
	// Now we some complex / custom add function from another file
	printf("ctr = %d\n", global_ctr);
	printf("myadd() = %d\n", myadd(a,b));
	printf("ctr = %d\n", global_ctr);
	//printf("internal_add() = %d (this is bad!)\n", internal_add(a,b));
}

