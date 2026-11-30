/* bitops.c - Show off binary operations
* author: Andrew Holland
*/

#include <stdio.h>
#include <string.h>
void printBinary(char * tag, unsigned int n);

int main(){
	// This is where knowing binary, hex, octal, denary becomes important
	puts("############ Discrete Basics ###########");
	unsigned short t = 1;
	unsigned short f = 0;
	printf("True:  %u\n", t);
	printf("False: %u\n",f);

	puts("\n############ Logical AND ###########");
	printf("%u & %u -> %u\n", f, f, f&f);
	printf("%u & %u -> %u\n", f, t, f&t);
	printf("%u & %u -> %u\n", t, f, t&f);
	printf("%u & %u -> %u\n", t, t, t&t);
	printf("AND: True, True, False -> %u\n", t&t&f);
	/*The ampersand
	// Where have you seen it before? 
	- If statements! (evaluating clauses)
		if (a && b) { ... }

	- logical ands (working with binary data)
		a & b -> result

	- Pointer addresses (unary op for goto location)
		&a
	*/

	puts("\n############ Logical OR ###########");
	printf("%u | %u -> %u\n", f, f, f|f);
	printf("%u | %u -> %u\n", f, t, f|t);
	printf("%u | %u -> %u\n", t, f, t|f);
	printf("%u | %u -> %u\n", t, t, t|t);
	printf("OR: True, True, False -> %u\n", t|t|f);

	puts("\n############ Logical XOR ###########");
	printf("%u ^ %u -> %u\n", f, f, f^f);
	printf("%u ^ %u -> %u\n", f, t, f^t);
	printf("%u ^ %u -> %u\n", t, f, t^f);
	printf("%u ^ %u -> %u\n", t, t, t^t);
	printf("XOR: False, False, True-> %u\n", f^t^f);

	puts("\n############ Logical NOT ###########");
	printf("~t -> %u\n", ~t); // t = 1 -> 0?
	printf("~f -> %u\n", ~f); // f = 0 -> 1?

	puts("\n############ Numbers Greater Than One ###########");
	// 1, 2, 4, 8, 16, 32, 64, ....
	// 0 : 0000 0000
	// 1 : 0000 0001
	unsigned short a = 12;  // 0000 1100
	unsigned short b = 10;  // 0000 1010
	unsigned short c = 255; // 1111 1111 

	printf("a(12) & b(10) = %u\n", a&b); 
	/*
	              12 & 10 -> 
	       12 &        10 -> 
	0000 1100 & 0000 1010 ->

	&&&&&&&&&
	0000 1100
	0000 1010
	---------
	0000 1000 (8)
	*/

	printf("a(12) | b(10) = %u\n", a|b);
	/*
	|||| ||||
	0000 1100
	0000 1010
	---------
	0000 1110 (14)
	*/

	printf("a(12) ^ b(10) = %u\n", a^b);
	/*
	^^^^ ^^^^
	0000 1100
	0000 1010
	---------
	0000 0110 (6)
	*/


	puts("\n############ Left Bit Shifting ###########");
	printf("a = %u\n", a);
	printf("a << 1 = %u\n", a << 1);
	printf("a << 2 = %u\n", a << 2);
	puts("");
	printf("b = %u\n", b);
	printf("b << 1 = %u\n", b << 1);
	printf("b << 2 = %u\n", b << 2);

	puts("\n############ Right Bit Shifting ###########");
	printf("a = %u\n", a);
	printf("a >> 1 = %u\n", a >> 1);
	printf("a >> 2 = %u\n", a >> 2);
	puts("");
	printf("b = %u\n", b);
	printf("b >> 1 = %u\n", b >> 1);
	// What will happen when we shift again (10 >> 1 == b0101 == 5)
	/*
		- It will be 10 (1010) again?
		- Carry it over (wrap the value around)
		- Will it break? 
	*/
	printf("b >> 2 = %u\n", b >> 2);
	puts("");
	printf("c = %u\n", c);
	printf("c >> 1 = %u\n", c >> 1);
	printf("c >> 2 = %u\n", c >> 2);

	puts("\n############ \"Wrap Around\" ###########");
	puts("The max value will contain only 1s in it");
	puts("If we simply wrapped the bits around, this value would not change");
	unsigned short max = ~0;
	/* What is ~0 doing?
	 * Run not on 0
	 * that will flip all the bits
	 * -> max value
	*/
	printf("max = %u\n", max);
	printf("max >> 31 = %u\n", max >> 31);
	printf("max << 31 = %u\n", max << 31);
	//printf("max >> 32 = %u\n", max >> 32); // converts it to zero
	//printf("max << 32 = %u\n", max << 32); // converts it to zero

	unsigned short min = 0;
	printf("min= %u\n", min);
	printf("min >> 31 = %u\n", min >> 31);
	printf("min << 31 = %u\n", min << 31);


	//puts("\n############ Mind Puzzle ###########");
	/* Swap the values of two variables */
	unsigned int x = 42;
	unsigned int y = 120;

	// Your challenge: Use only the operators introduced today.
	// Hint: you could chain any of the together
	// Hint 2: You could use self-inverse property

	//puts("\n############ Printing Binary ###########");
	// Binary was not default in C language
	// There is not printf option for binary
	// Have to "roll your own" binary printing

	printBinary("a", a); puts("");
	printBinary("b", b); puts("");
	printBinary("c", c); puts("");
	return 0;
}

void printBinary(char * t, unsigned int n){
	char buf[strlen(t) + 1];
	strcpy(buf, t);
	strcat(buf, ":");
	const char * tag = buf;

	printf("%-6s%3d\n", tag, n);
	for (int i = 7; i >= 0; i--){
		printf("%d", (n >> i) & 1);
		printf( i == 4 ? " " : "");
	}
	puts("");
}


