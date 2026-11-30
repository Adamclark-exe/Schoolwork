/* more-pointers.c - Demonstrate multiple pointer related syntax 
 * author: Andrew Holland
 */

#include <stdio.h>
#include <stdlib.h>


// NAME| Address | Value
int x = 12;
// xp | Address | X's Adress
int * xp = &x;

#define ARR_SIZE 5

void greet();
int add(int a, int b);
int sub(int a, int b);
int calculate(int (*operation)(int, int), int x, int y);

void greet(){
    printf("Hello Pointer World!\n");
}

int add(int a, int b){
    return a + b;
}

int sub(int a, int b){
    return a - b;
}

int calculate(int (*operation)(int, int), int x, int y){
    return operation(x, y);
}

void main(){
	//1D Array aka Array
	int arr[ARR_SIZE];
	// 2D Arrays aka 2D Matirx
	//N:M => N rows and M Columns
	int arr2d[ARR_SIZE][ARR_SIZE];
	for (int i = 0; i < ARR_SIZE; i++){
		for (int j = 0; j < ARR_SIZE; j++){
			arr2d[i][j] = i+j*2;
			printf(" [%d][%d]: %d", i, j, arr2d[i][j]); 
		}
		puts("");
	}

	// Double Pointers: pointers that point to pointers
	int num = 10;
	//dereference to get  the value of num
	int * ptr = &num;
	//Derenference again using another *
	int **pptr = &ptr;

	printf("num = %d\n", num);
	printf("*ptr = %d\n", *ptr);
	// ICEX-00: How would you dereference the double pointer to get num?
	//Dereference twices
	printf("pptr = %d\n", **pptr);

	// 2D arrays as pointers
	char *fruits[4] = {"apple", "banana", "cherries"};
	//10 = rows
	for (int i = 0; i < 4; i++){
		printf("*ptr[]:%s\n", fruits[i]);
	}

	char **fptr = fruits;
	printf("**ptr aka fptr[1]: %s\n", fptr[1]);
	// -> "banana\0"
	printf("**ptr: %c\n", fptr[2][0]);
	// -> C

	// Function Pointers!
	// Make sure your pointer matches the return type of ALL functions you intend to use
	// This is simply copying the function prototype: RET_TYPE (*ptr_name)(function_arguments...)
    void (*func_ptr)() = greet;  // void greet()
	//note: we assign just greet, not greet()  => Calling vs reference
	//all function definitioons live in the text = greet is just an adress
	int (*op)(int,int); // matches BOTH add and sub: int func_name(int, int) -> int (*ptr)(int,int)
    func_ptr(); //Function calls effecctively are pointers that invoke all of the operations at a memory adress

    printf("Addition:\t%d\n", calculate(add, 5, 3));
    printf("Subtract:\t%d\n", calculate(sub, 5, 3));
}
