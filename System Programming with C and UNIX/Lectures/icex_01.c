/* icex_01.c - In-Class Exercise 01
 * Author: Adam Clark
 */

#include <stdio.h>

void main(){
	// ICEX-01-00: Convert the following base2 number to its base10 equivalent
	// A: 1010 -> (1 * 2^3) + (0 * 2^2) + (1 * 2^2) + (0 * 2^2) == 10

	// ICEX-01-01: Write the 2's complement number for the following (first bit == negative)
	// A: 1011 -> (-1 * 2^3) + (100) == -4
	// B: 0110 -> (0 * 2^3) + (110) == 6

	// ICEX-01-02: What would the printed outputs for the following?
	// A: int a01 = 20 / 3; == 6
	// B: float a02 = 20 / 3; == 6.0000
	// C: float a03 = 20 / 3.0; == 6.66667
	// D: Why did the last one differ?
    //systems of floats versus systems of integers

	// ICEX-01-03: What would the value of 'var' be at each step?
	// A: var = 20; -> 20
	// B: var %= 3; -> 2
	// C: var *= 2; -> 4
	// D: var %= 2; -> 0

	// ICEX-01-04: Update the code's logic to make it print 'Bingo!'

	int ex4_a = 10;
	float ex4_b = 7.0;
	int ex4_c = 5;
	int ex4_d = 1;

	if (ex4_a < ex4_b){
		puts("High");
	}
	else if (ex4_b < ex4_c || ex4_d > ex4_a){
		puts("Mid");
	}
	else if (ex4_c > ex4_a && ex4_d > ex4_a){
		puts("Bingo!");
	}
	else { 
		puts("Low");
	}

	// ICEX-01-05: Whats the value of variables 'a', 'b', and 'c'?
	int a = 1; 
	int b = ++a; // b = a + 1 = 2; a = a + 1 = 2
	int c = a++; // c = a, ; a = a + 1 = 3
    // a = 3, b = 2, c = 2

	// ICEX-01-06: 
	// A: What is the output if character = 'A'? 
	// B: Correct the code to only print the Character for its respective case.
	char character = 'A';
	switch(character){
		case 'A':
            puts("A");
            break;
		case 'B':
			puts("B");
            break;
		case 'C':
			puts("C");
            break;
		default:
			puts("D");
	}

}




