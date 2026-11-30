#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    void (*func)();
    char name[32];
} Target;

void benevolent() {
    printf("Benevolence Applied\n");
}

void malicious() {
    printf("Malicious schenanigans afoot\n");
}

int main() {
    Target *t = malloc(sizeof(Target));
    t->func = benevolent;
    strcpy(t->name, "TargetObject");

    printf("Calling t->func:\n");
    t->func();

    free(t);  // Pointer is freed but is used after potential Use After Free (UAF) exploit

	/* Simulate attacker reuse of memory
	 * This instance is simply reallocating memory
	 * Real attacks can take various forms
	 * Very probably you have some routing logic referencing some pointer object 
	 * Read here form more details
	 * https://learn.snyk.io/lesson/use-after-free/?ecosystem=cpp
	 * https://learn.snyk.io/catalog/?format=lesson&categories=cpp
	*/
    char *evil = malloc(sizeof(Target));
    void (**new_func_ptr)() = (void (**)())evil;
    *new_func_ptr = malicious;

    printf("Calling t->func again after free (UAF):\n");
    t->func();  // Exploited Use-after-free 

    // Clean up
    free(evil);
    return 0;
}

