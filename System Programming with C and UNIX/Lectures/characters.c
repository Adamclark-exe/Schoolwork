/* characters.c - Show off character base functions
*/

#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>

#define BUFFER_SIZE 256

void main(void){
    printf("%s\t%s\n", "1", isdigit('1') ? "is a digit" : "is not a digit");
    printf("%s\t%s\n", "A", isdigit('A') ? "is a digit" : "is not a digit");
    
    printf("%d\n", isdigit('1'));
    printf("%d\n", isdigit('A'));

    // C has no built in string formatter for bool
    char c = '1';
    bool d = isdigit(c); // #include <stdbool.h>
    printf("%c isdigit? %s\n", c, d ? "true" : "false");
    c = 'A'; d = isdigit(c);
    printf("%c isdigit? %s\n", c, d ? "true" : "false");

    // Few more examples
    puts("Few more standards");

    c = 'A'; d = isalpha(c); // is alphabet char
    printf("%c isalpha? %s\n", c, d ? "true" : "false");
    c = '1'; d = isalpha(c); // is alphabet char
    printf("%c isalpha? %s\n", c, d ? "true" : "false");
    c = '%'; d = isalpha(c); // is alphabet char
    puts("%c"); // escapse the '%' so it can print
    printf("%c isalpha? %s\n", c, d ? "true" : "false");

    c = 'A'; d = isxdigit(c); // is hex digit
    printf("%c isxdigit? %s\n", c, d ? "true" : "false");
    c = '1'; d = isxdigit(c); // is alphabet char
    printf("%c isxdigit? %s\n", c, d ? "true" : "false");
    c = '%'; d = isxdigit(c); // is alphabet char
    printf("%c isxdigit? %s\n", c, d ? "true" : "false");
    c = 'X'; d = isxdigit(c); // is alphabet char
    printf("%c isxdigit? %s\n", c, d ? "true" : "false");

    // Character manipulation
    puts("Character Manipulation");
    c = 'a'; d = islower(c);
    printf("islower(%c)? -> %s ->%c\n", c, d?"true":"false", tolower(c));
    c = 'A'; d = islower(c);
    printf("islower(%c)? -> %s ->%c\n", c, d?"true":"false", tolower(c));

	// Character Encoding
    // All characters are actually short ints! 
	// ASCII : https://en.wikipedia.org/wiki/ASCII
    //char c -> compiler char c  == short int c
    c = 'A'; //A  = 65
    printf("%c = %d\n", c, c);
    c += 35;
    printf("%c = %d\n", c, c);

	printf("lower:%c\n", tolower(c));
	printf("upper:%c\n", toupper(c));

}