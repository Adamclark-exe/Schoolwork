// utility.h - demonstrate header file

// headers normally start with 'Definition guarding'
// We want to ensure everything is defined only once
#ifndef SECOND_HEADER // If NOT defined
#define SECOND_HEADER // safely define it to block in future

// Function prototypes and other defs go here!

// Exteranlly linkable objects
extern int global_ctr; // declare the global, special word: EXTERN
int myadd(int, int); // functions are external by default

#ifndef DEBUG // Can use it for any noteworthy definition 
#define DEBUG 1
#endif

// What if you don't want another file to find internal_add()?
/* We have two options: 
 * 1) Most direct 		- Don't link it / define it
 * 2) Internal Linkage	- enforce static!
*/
static int internal_add(int,int);
#endif
