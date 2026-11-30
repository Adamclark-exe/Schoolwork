/* timing.c - demonstrate basic cpu optimizations, and benchmarking
*/

#include <stdio.h>
#include <time.h> // Timing header for benchmarking
#include <math.h>

struct timespec start, end; // from time.h

void start_timer();
void stop_timer(const char* tag);
void force_sleep();
void timing_demo();
static inline int inline_square(int x);
int my_square(int x);
void inline_demo();
void strength_reduction_demo();
int time_unrolled_shift(int runs);
float time_unrolled_pow(int runs);
int time_shift(int runs);
int time_mult(int runs);
float time_power(int runs);
void force_sleep();
void start_timer();
void stop_timer(const char* tag);

int main() {
	//timing_demo();
	//inline_demo();
	strength_reduction_demo();
    return 0;
}

void timing_demo(){
	puts("\n##### Timing Demo");
	start_timer();
    force_sleep();
	stop_timer("sleep");
}

void start_timer(){
    clock_gettime(CLOCK_MONOTONIC, &start);
}

void stop_timer(const char* tag){
    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("Time taken (%s): %f seconds\n", tag, elapsed);
}

void force_sleep(){
	struct timespec req;
	req.tv_sec = 1; // seconds
	req.tv_nsec = 257777000; // nano seconds
	nanosleep(&req, NULL); // sleep for 1.257777 seconds
}

int my_square(int x){
	;
	;
	;
	;
	;
	;
	;
	return x * x;

}

static inline int inline_square(int x){ // Inline the function (not #define)
	return x * x;
}

#define define_square(x)((x) * (x))

// single ';' is called no-op == no operations aka do nothing

void inline_demo(){
	puts("\n##### Inline Demo");;
	start_timer();
	int runs = 9999999;
	for (int i = 0; i < runs; i++){
		my_square(i);
	}
	stop_timer("my_square()");

	start_timer();
	for (int i = 0; i < runs; i++){
		inline_square(i);
		// inline: 
		/* ;;;;;;; return x * x;*/
	}
	
	stop_timer("inline_square()");

	start_timer();
	for (int i = 0; i < runs; i++){
		define_square(i);
		// #define define_square(x)((x) * (x))
		//define_square(i++);
		// What will happen to the #define?
		/*
		x = i++ || x = i; i = i + 1;
		(i++) * (i++)			
		*/

	}
	stop_timer("define_square()");

}

void strength_reduction_demo(){
	// Process of using faster operators
	puts("\n##### Strength Reduction");
	int x = 1;
	int y = 1;
	float z = 1.0;
	int runs = 9999999;

	//printf("x = %lf\n", time_power(runs));
	printf("x = %d\n", time_mult(runs));
	printf("x = %d\n", time_shift(runs));
	printf("x = %lf\n", time_unrolled_pow(runs)); 
	printf("x = %d\n", time_unrolled_shift(runs));
}

float time_power(int runs){ // Calculate 2^31
	float x = 1;
	start_timer();
	for (int i = 0; i < runs; i++){
		x = 1; 
		for (size_t i = 0; i < 31; i++){
			// Whats hapening in here?
			/*
			1) Make sure x is at least 1
			2) We calculate 2^(i+1)
			3) Return? x = 2^31
			*/
			if (x <= 0) { x = 1;} else {x = pow(2, i+1); };
		}
	}
	stop_timer("pow(2,i)");
	return x;
}

int time_mult(int runs){
	int x = 1;
	start_timer();
	for (int i = 0; i < runs; i++){
		x = 1; 
		for (size_t i = 0; i < 31; i++){
			if (x == 0) { x = 1;} else {x *= 2; };
		}
	}
	stop_timer("x*=2");
	return x;
}

int time_shift(int runs){
	int x = 1;
	start_timer();
	for (int i = 0; i < runs; i++){
		x = 1;
		for (size_t i = 0; i < 31; i++){
			if (x == 0){ x=1;}else{x <<= 1;};
			// Equivalent operations?
			// We do <<= 1, 31 times in this loop
			// x <<= 31;
		}
	}
	stop_timer("x<<=1");
	return x;
}

float time_unrolled_pow(int runs){
	float x = 1;
	start_timer();
	for (int i = 0; i < runs; i++){
		x = pow(2, 31);
	}
	stop_timer("pow(2, 31)");
	return x;
}

int time_unrolled_shift(int runs){
	int x = 1;
	start_timer();
	for (int i = 0; i < runs; i++){
		x = 1;
		x <<= 31;
	}
	stop_timer("x<<=31");
	return x;
}
