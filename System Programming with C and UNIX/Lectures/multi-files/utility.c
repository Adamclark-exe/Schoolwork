/* utility.c - demonstrate exporting in multi-file programs
*/
// We don't need main on auxillary files (file we just import from)
#include "utility.h" // Typically include our own header to catch remanes/changes
#include <stdio.h>

// THERE CAN BE ONLY ONE MAIN
/*
void main(){
	puts("multiple main definition");
}
*/


int global_ctr = 0; // init the global in its implementation

int glbl = 12;

// Logically some complex thing thats imported
int myadd(int a, int b){
	internal_add(a,b);
}
// Detect name/function changes (comment out function above)
// int myadd(double a, int b){}

// Internal logic we want obsucred
int internal_add(int a, int b){
#ifdef DEBUG
	puts("Debug mode: second");
#else 
	puts("Debug NOT active: second");
#endif
	++global_ctr;
	return a + b + a;
}
