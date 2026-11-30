/* buffer_overflow.c - Show off buffer overflows 
*/

#include <stdio.h>

void main(void){
    char string1[] = "first"; 
    char test1[4]; 
    int num = 42;
    printf("num: %d\n", num); 
    puts("enter any value");
    scanf("%s", test1);
    printf("%s\n", test1);

	// gcc -fno-stack-protector
    printf("num: %d\n", num);

	// turn of -fno-stack-protector and try again

	// Removing null char
}
