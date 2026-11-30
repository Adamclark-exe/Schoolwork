#ifndef MYTIME_H
#define MYTIME_H
#include <time.h> // Timing header for benchmarking

void start_timer();
void stop_timer(const char* tag);
void force_sleep(int secs, int nsecs);

static struct timespec start, end;

void start_timer(){
    clock_gettime(CLOCK_MONOTONIC, &start);
}

void stop_timer(const char* tag){
    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("Time taken (%s): %f seconds\n", tag, elapsed);
}

void force_sleep(int secs, int nsecs){
	struct timespec req;
	req.tv_sec = secs; 
	req.tv_nsec = nsecs; 
	nanosleep(&req, NULL);
}

#endif
