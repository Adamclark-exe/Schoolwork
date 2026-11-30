/* macros.c - Demonstrate other processing macros
 * macros are pre-processed in-line replacements
 * Starts with hash #<keyword> where keyword is pre-defined
 * We've already seen #include and #define
*/

#include "stdio.h"

#define UNSAFE_FLAG 1
#define PI 3.14159
// We can also define functions! 
// #define NAME(args) <code>
#define ADD(x, y) (x + y) 

// We can change semantics at compile time!
#ifdef UNSAFE_FLAG 
#define SQUARE(x) (x * x)
#define CIRCLE_AREA(x) (PI * SQUARE(x))
#else
// define a safe circle_area
#endif



void main(){
	int x = 4, y =3;
	printf("x = %d\t y = %d\n", x, y);
	printf("ADD(%d,%d) = %d\n", x, y, ADD(x,y));
	printf("circle_area(4) = %.2lf\n",CIRCLE_AREA(4)); 
	printf("circle_area(x) = %.2lf\n",CIRCLE_AREA(x)); 
	printf("circle_area(y+1) = %.2lf\n",CIRCLE_AREA(y+1));
}
