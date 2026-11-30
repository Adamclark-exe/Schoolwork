/* icex-04-more-pointers.c - Working with pointers*/

#include <stdio.h>
#include <stdlib.h>

void x00(){
/*
ICEX-00: 
	Write a pointer to p3 and print the dereference all the way back to n;
*/
int n = 42;
int *p1 = &n;
int **p2 = &p1;
int ***p3 = &p2;
int ****p4 = &p3;

printf("x00: %d\n", ****p4);
}

void x01(){ // ICEX-04-01:

//ICEX-01: Write a function pointer for the following prototypes
//a) void test(int n, double y, float k);
printf("x1-a: %s\n", "void (*ptra)(int, double, float);");
//b) char ** wild (char * con, char * cat, char ** n8,  int n)
printf("x1-b: %s\n", "char (*ptrb)(char*, char*, char*, int)");
//c) double think(int (*foo)(), int * x);
printf("x1-c: %s\n", "double (*ptrc)(int, int)");

}

void x02(){
	/* ICEX-04-02-a: 
	Modify your main function to pass every CLI argument to this function and print them.
	NOTE: You will need to update this functions prototype!
	*/
 }

 char *c[] = {
     "ENTER",
     "NEW",
     "POINT",
     "FIRST"
 };
 char **cp[] = {  c+3, c+2, c+1, c };
 //This reverses the c Array
 char ***cpp = cp;
 void x03(){
	 /* ICEX-04-03
	 	What is the output of the following code and explain exactly how it reached that output? The Output is POINTER STEW
		Formally, explain every operator and which indices are utilized to produce that output 
		EX: if the Output was 'ENTER' and we utilized c[0] as the output We could say "c[0] points to the first word
		"ENTER" in the c array, and we outputed the entire string. 
	 */
	 printf("x03: ");
     printf("%s", **++cpp ); 
	 //This graps "POINT" from the char pointer array by looking at cpp, and then the pre processor  ++cpp points at the second index of cp
	 //index 2 of cp is is pointing at "Point"
     printf("%s ", *--*++cpp+3 ); 
	 //
     printf("%s", *cpp[-2]+3 ); 
     printf("%s\n", cpp[-1][-1]+1 );
 }

 void x04(){
	 /* ICEX-04-04
	  * Write a new function named my_pointer_stew() which takes tha values and changes the operations to create a new
	  * word or statement. For instance, you could make the set of words state "TWISTER" by changing the operations on 
	  * the array. You may only use dereferences and poniter arithmetic.
	  */

 }

 int main(int argc, int argv[])
 {
	 x00();
	 x01();
	 x02();
	 x03();
	 x04();
     return(0);
 }

