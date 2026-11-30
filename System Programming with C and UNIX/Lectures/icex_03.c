/* icex-03-ptrs-n-printing.c - Demonstrate pointers and pretty printing
 * author: Andrew Holland
 */

#include <stdio.h>

void foo(int *);
void bar(int);
void baz(int *);
void pointers();
void icex_03();

void main(){
	pointers();
	icex_03();
}

void foo(int * ptr){
	int i = 10;
	ptr = &i;
	printf("ptr: %d\n", *ptr); 
}

void bar(int  var){
	var += 10;
}

void baz(int * ptr){ // pass the pointer by reference
	*ptr += 271; // deref, assign the added value
}

void pointers(){
	// Addresses
	int var;
	puts("Enter an int");
	scanf("%d", &var);
	printf("var's value   = %d\n", var);
	printf("var's address = %p\n", &var);

	// Define pointers for each of the following variables
	char c = 'c';
	int i = 10;
	double d = 42.0;
	float f = 21.0;
	int arr[] = {1,2,3,4,5}; // Define for the 1st element

    //TYPE * var name
    //CONVENTIONS: p_{name} or {name}Ptr
    char*cPtr = &c; // pointer for te C variable
    int*iPtr = &i;
    double*dPtr = &d;
    float*fPtr = &f;

    //pointer to  the first element of an array
    //we don't care the fact that it is in an array, so we treat it as an integer
    int*arrPtr = &arr[0];

	// Printing Pointers
	puts("\nVariable Values");
	int * ptr = &i; // assign to the adress of the 'var' variable
	printf("ptr address = %p \n", &ptr); // print the address of the ptr
	printf("ptr value = %p \n", ptr ); // print the value of the ptr


	// Dereference the pointer to print the value
	// What would be the type of the dereferenced ptr?
	puts("\nDereferencing");
	printf("deref value = %d \n", *ptr); 
	printf("deref address = %p \n", &*ptr); //getting the address of the value that we're dereferencing

	// How do you print the address of the dereferenced variable?
	printf("&*ptr (dereferenced address) = %p \n", &*ptr);

	// Pointer sizes
	printf("sizeof(char):%zu\n", sizeof(c));
	printf("sizeof(int):%zu\n", sizeof(i));
	printf("sizeof(float):%zu\n", sizeof(f));
	printf("sizeof(double):%zu\n", sizeof(d));
    //why 8 instead of the sizeof the data? it's storing the address, not the origional data
    //why different types? it helps the compiler reference the correct address

	// Write out sizeof for each pointer you defined earlier
	printf("sizeof(*char):%zu\n", sizeof(  c));
	printf("sizeof(*int):%zu\n", sizeof(  ));
	printf("sizeof(*float):%zu\n", sizeof(  ));
	printf("sizeof(*double):%zu\n", sizeof(  ));

	// Null Pointers
	int * nullPtr; //any uninit var is assigned '\0'

	// What do you think will happen if we dereferece a null pointer?
	// Uncomment the line belowe after you make your guess

	printf("nullPtr: %p\n", *nullPtr); //A segmentation fault occurs, it's trying to access an address that doesn't exist in memory

	// Scopes and Pointers
	int x = 19;
	int * xPtr = &x;
	int * yPtr;
	foo(xPtr);
	foo(yPtr);
	// What do you think will happen? Uncomment when ready and record what happens.
	//printf("yptr: %d\n", *yPtr); //a segfault occurs, i is not in scope of main, so any data in the frame of foo() is destroyed after running. This is called a dangling pointer
	//printf("xptr: %d\n", *xPtr); //dangling pointer.

	// Passing Variables
	int b = 42;
	bar(b);
	// What will bar be?
	printf("bar = %d\n", b); //still refeences the initial variable, since the address is still holding 42

	// Passing Pointers : Passing by reference
	int * bPtr = &b;
	baz(bPtr);
	// What will pointer value be?
	printf("bPtr = %d\n", *bPtr);
    //this works, because we are telling the machine to change the data at the dereferenced address
}

void icex_03(){
	/* Icex-03.01 - Centering some text
	 * Re-create a format strings to recreate the following
	 * |  42  | 
     * 
	 * What is the total field width of the example? 6
	 * HINT: You will want to use some precision... 
	*/
	int i01 = 42;
	char * icex01 = "";
	printf(icex01, i01);

	/* ICEX-03.02 - Center on one and three digits as well
	 * Create a format string when you have one or three digit numbers
	 * EX: |   9  |
	 * EX: |  42  |
	 * EX: |  100 |
	 * NOTE: the field width is the same number as above
	 * HINT: You may utilize control flows (if, switch, etc)
	 * HINT: You can paramaterize width arguments in the format string
	 */
	 int i02_1 = 9;
	 int i02_2 = 42;
	 int i02_3 = 100;
	 char * icex02= "";
	 printf(icex02, i02_1);
	 printf(icex02, i02_2);
	 printf(icex02, i02_3);
	
	/* ICEX-03.03 - Printing Variables
	 * Print the values to match the example belowe
	 * | 10 | 42 | 23.81% | <num_addr> | <num_ptr_*> | <num_ptr_addr> |
	 * Where
	 * num_addr     : is the address of the num variable
	 * num_ptr_*    : is the defereferenced value of num
	 * num_ptr_addr : is the address of the num_ptr variable
	 */
	int num = 10;
	int * numPtr = &num; 
	int base = 42;
	float percent = (float) 10 / (float) 42;

	char * icex_03 = "";
	printf("%4d" icex_03, );

}