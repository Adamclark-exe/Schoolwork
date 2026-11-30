/* strings.c - Introduce Strings in C
 * author: Andrew Holland
 */

#include <stdio.h>
#include <string.h> // String helper functions 

#define BUFFER_SIZE 256

void main(){

	// Strings
	char str1[] = "IU!";
	// printing a string: %s
	printf("str1: %s\n", str1);
	// Size of an array aka number of elements using sizeof()
	// size_t sizeof(Expression) 
	// size_t is unsigned int which is great for iterating loops!
	printf("sizeof(str1):%lu\n", sizeof(str1) / sizeof(str1[0]));

	// Null Termination
    // Null character: '\0'
    //Null indicates where the string actually ends
	char str1_actually[] = {'I', 'U', '!', '\0'};

	printf("%d\n", strcmp(str1, str1_actually));

	// Non-Null Terminated: Undefined!
	printf("str1:%s\n", str1);
	str1[3] = '!'; // This is removing the '\0' (null) character!
	printf("str1:%s\n", str1);
	// What did it print?
	// Undefined behaviour! C will keep going until it finds a '\0'
	// It just so happens we had a variable after str1 to be printed
	// It very well could have crashed the code
	
	// String Helpers : https://en.cppreference.com/w/c/string/byte
	puts("\n Investigate helpers");
	char x[] = "Hello Class!";
	printf("x:%s\n", x);
	printf("length:%zu\n", strlen(x));

	char src[]= "I'm unique...right?"; //source
	char dst[BUFFER_SIZE]; // destination
	printf("copied:%s\n", strcpy(dst,src));
	printf("dst:%s\n", dst);

	char con[] = "taco";
	char cat[] = "cat";
	printf("concat:%s\n", strcat(con, cat));

	/* String comparison : Think about ASCII!
		-1 	-> lhs appears before rhs lex order
		 0 	-> equivalent strings
		+1	-> rhs appears before lhs in lex order
	*/
	char lhs[] = "Hello there!";
	char rhs[24] = "Hello bear!";
	printf("cmp1: %d\n", strcmp(lhs, rhs));
	printf("cmp2: %d\n", strcmp(lhs, lhs));
	char grevious[] = "General Kenobi!";
	printf("cmp3: %d\n", strcmp(lhs, grevious));

}