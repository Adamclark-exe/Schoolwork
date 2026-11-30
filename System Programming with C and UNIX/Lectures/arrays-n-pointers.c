/* arrays-n-pointers.c - Demonstrate array and pointer syntax
 * Author: Andrew Holland
 */

#include <stdio.h>
#define NS_ELEMENTS 5

void foo(int * ptr);
void foobar(int * ptr, int n);


void main(){
	// Pointer arithmetic
	puts("##### Pointer Arithmetic #####");
	// Declare some Ints
	int x = 5;
	int y = 10;
	int * px = &x;
	int * py = &y;

	puts("\n\t Initial Addresses");
	printf("px @ %p = %d\n", px, *px);
	printf("py @ %p = %d\n", py, *py);

	
	// Pointer Arithmetic: Increment / Decrement(increases the sizeof, not necessarily the value)
	puts("\n##### Pointer Increment / Decrement #####");
	//x is size 4, because it is an int, a double would be 8 bits etc...
	printf("@px:  %p\n", px);
	printf("++px: %p\n", ++px);
	printf("--px: %p\n", --px);

	// Pointer Arithmetic: Addition / Subtraction
	puts("\n##### Pointer Addition / Subtraction #####");
	printf("(px) -> &x :\t %p\n", px);
	printf("px+1:\t\t %p\n", px + 1);
	printf("(px)->&x+1:\t %p\n", px += 1); //px = px + (1*sizeof(int))
	printf("(px)->&x:\t %p\n", px -= 1);
	// Will this be negative or positive?
	printf("py - px: %zu\n", (py -  px) * sizeof(int)); // adresses are just numbers so we get 4

	// Pointer Arithmetic: Numeric Overflows
	// Will this be negative or positive?
	printf("px - py: %zu\n", (px -  py) * sizeof(int));
	// Why did we get that result?
	//a numeric overflow error occurs, %zu is an unsigned integer, so we can only express positive numbers => the code returns the maximum possible unsigned integer
	printf("px - py: %zu\n", (px -  py) * sizeof(int));

	// What do you think this will do?
	//printf("%p\n", px *= 2);
	//printf("%p\n", px *= py);

	// Pointer Arithmetic: Comparison
	puts("\n##### Pointer Arithmetic: Comparison #####");
	int a = 1;
	int b = 1;
	int * pa = &a;
	int * pb = &b;
	printf("pa == pb ? %d\n", pa == pb); //false because while the values are the same, the adreeses are different
	//how do we dereference?
	//The Asterix!
	printf("*pa == *pb? %d\n", *pa == *pb); // True!

	
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################

	// Pointer Arithmetic: Why Bother?
	// It makes it easy to access blocks of same typed data!
	puts("\n##### Pointer Arithmetic: Why Bother? #####");
//these all just get stored in the stack, but the adresses are store next to each other, differentiated byt the size of each respective variable.
//in this case each adress is 4 bites apart, becuase they are storing integers
	int n1 = 10;
	int n2 = 20;
	int n3 = 30;
	int * pn = &n1;

	puts("\nPrint numbers layed out in stack");
	printf("n1 @ %p = %d\n", &n1, n1);
	printf("n2 @ %p = %d\n", &n2, n2);
	printf("n3 @ %p = %d\n", &n3, n3);

	//pointer increments
	puts("\n##### Pointer increment/decrement");
	printf("*pn @ %p = %d\n", pn, *pn++); // increment pointer by 1
	// *pn => 10
	//++ => pn = pn+1
	//pn++ =? return pn; pn + 1
	//*pn++ = * return pn); pn = pn + izeof(int)
	printf("*pn @ %p = %d\n", pn, *pn++); // increment pointer by 1
	printf("*pn @ %p = %d\n", pn, *pn++); // increment pointer past n3

	//why is this familiar? ARRAYS ARE POINTERS!
	//this is called syntactic suger, so writing arr[] does the same thing as lines 102-109

	// What will it print now?
	printf("*pn? @ %p = %d\n", pn, *pn); // This prints an arbitrary peice of data/whatever is there

	// Pointer Arithmetic: Addition / Subtraction
	puts("\n##### Pointer Arithmetic: Addition / Subtraction");
	pn = &n1; // Set the address back to where n1 lives
	printf("*pn     @ %p = %d\n", pn, *pn); // Display pointer
	printf("*(pn+1) @ %p = %d\n", pn, *(pn+1)); // Display one address past pointer
	printf("*(pn+2) @ %p = %d\n", pn, *(pn+2)); // Display two addresses past pointer
	// Try with non-integer
	// printf("pn+2:%d\n", *(pn+2.0));


	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################
	// ########################################################################################


	// ARRAYS ARE POINTERS!
	//this all prints the same thing
	puts("\n##### Arrays are Syntactic Sugar!");
	int ns[] = {10,20,30,40,50};
	pn = ns; // NOTE &ns since ns is already an address as a pointer!!!!
	for (int i = 0; i < 5; i++){
		printf("ns[%d]   @ %p = %d\n", i, &ns[i], ns[i]);
		printf("*(pn+%d) @ %p = %d\n", i, &pn+i, *(pn+i));
		// IC: Convert ns[i] to its pointer dereferenced equivalent!
		puts("");
	}

	// Size of Array review
	// We can calculate the size of the array elements here
	size_t elements = sizeof(ns) / sizeof(ns[0]);
	printf("ns elms : %zu\n", elements);
	
	// Passing arrays to functions
	puts("\n##### Passing Arrays to Functions #####");
	foo(ns);
	foobar(ns, NS_ELEMENTS);
	for (int i = 0; i < NS_ELEMENTS; i++){
		printf("ns[%d]: %d\n", i, ns[i]);
	}
	size_t n = 1, m = 2;
	printf("x-y:%zu\n", n - m);
	printf("x-y:%zu\n", m - n);

}

void foo(int ptr[]){
	// What do you expect this to be?
	size_t elements = sizeof(ptr)/sizeof(ptr[0]);
	printf("foo elms: %zu\n", elements);
	//this prints 2, beause pointers are the same size a double(8 bits)
	//this is the same as saying the sizeof(double)/sizeof(int)
	//the reason this doesn't work, is because it is outside of the scope, so specificity matters(cannot reference the array in main)
}

void foobar(int ptr[], int n){
	// It is good practice to pass a size argument OR use some #define variable
	for (int i = 0; i < n; i++){
		ptr[i] = ptr[i] / (i+1);
	}
}
