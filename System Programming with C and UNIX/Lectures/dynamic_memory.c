
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h> // malloc, free
#include <string.h>
#include <ctype.h>

#define ERR 1
int malloc_demo();
#define ARRAY_SIZE 1000000000 // each array allocated this size!
int dynarrays();
#define BUFFER_SIZE 16
int free_demo();
int calloc_demo();
int realloc_demo();
int realloc_dynamic_buffer();

int main(){
	int status = malloc_demo(); // line 15
	if (status == ERR){return ERR;}

	status = dynarrays(); // line 74
	if (status == ERR){return ERR;}

	status = free_demo(); // line 106
	if (status == ERR){return ERR;}

	status = calloc_demo(); // line 137
	if (status == ERR){return ERR;}

	status = realloc_demo();// line 194
	if (status == ERR){return ERR;}

	return 0;
}

int malloc_demo(){ // main: 8
	int n;

	// Ask the user for the size of an array
	puts("Enter the number of items");
	scanf("%d", &n);

	// We can allocate an array the size of n!
	// Runtime allocation instead of compile time allocation
	// Compile: array[n] where n is predefined
	// Runtime: we can take the input and use whatever n
	int * arr = (int *)malloc(n * sizeof(int)); 
	float * arr2 = (float *) malloc(n * sizeof(float));
	float * arr3 = (float *) malloc(n * 8 ); // recommend to use type but this is valid 

	// allocate n # of ints ^

	// CHECK if NULL
	// if its null the array was not allocated
	// More saftey / sanity check
	if (arr == NULL){
		perror("Failed to allocate memory");
		return ERR;
	}

	// Intialize data since malloc doesn't 
	for (int i = 0; i < n; i++){
		arr[i] = i * 10;
	}
	// Print the array
	for (int i = 0; i < n; i++){
		printf("[%d]:%d\n", i, arr[i]);
	}
	// If we didn't have malloc what would we do?
}

int dynarrays(){
	int **arrays = NULL;
	int count = 0;
	while(1){
		// allocate an array
		arrays = (int **) malloc(sizeof (int *) * (count + 1));
		if (arrays == NULL){
			perror("Failed to allocate memeory");
			break;
		}

		// Allacate integer array
		arrays[count] = (int *) malloc (sizeof (int) * ARRAY_SIZE);

		if (arrays[count] == NULL){ // What is this checking?
			perror("Faled to allocate memory for array elements\n");
			break;
		}

		count++;
		printf("Allocated array #%d\n", count);
		usleep(100); // just for demo
	}
}

// Our code requires the user input to be all CAPs
void preprocess_buffer(char *buffer){
	for (int i = 0; buffer[i] != '\0'; i++){
		buffer[i] = toupper((unsigned char) buffer[i]);
	}
}

int free_demo(){
	char *buffer = (char *)malloc(BUFFER_SIZE * sizeof(char));
	// What do we do after allocation? 
	// Need to check what?
	// Guess: size or memory
	// ALWAYS check for NULL
	if (buffer == NULL){
		perror("Failed to allocate");
		return 1;
	}

	// Encouraged to init values
	buffer[0] = '\0';

	printf("enter a string (max %d chars):\n", BUFFER_SIZE -1);
	fgets(buffer, BUFFER_SIZE, stdin);
	// Why would we use fgets? fgets we can predfined also add newline

	buffer[strcspn(buffer, "\n")] = '\0';

	preprocess_buffer(buffer);
	printf("Processed: %s\n", buffer);

	free(buffer); // This frees the memory of buffer!
	// free(buffer); // What happens if we free it again?
	buffer = NULL; // This avoids 'dangling pointers'
	// free(buffer); //Free on a null pointer?
	puts( buffer == NULL ?  "Freed buffer" : "Whoops");
	
}

int calloc_demo(){
	int n;

	// Ask the user for the size of an array
	puts("Enter the number of items");
	scanf("%d", &n);

	// calloc usage
	int * arr = (int *)calloc(n, sizeof(int));

	if (arr == NULL){
		perror("Failed to allocate memory");
		return ERR;
	}

	// Dont need to init if 0 is acceptable
	// Print the array
	for (int i = 0; i < n; i++){
		printf("[%d]:%d\n", i, arr[i]);
	}

	return 0;
}

int realloc_demo(){
	realloc_dynamic_buffer();
	realloc_downsize_demo();
}

int realloc_dynamic_buffer(){
	char * buffer;
	int bufferSz = BUF_INCR;
	int cnt = 0;

	if(!(buffer = malloc(BUF_INCR))){ // Same as null check
		return 1;
	}

	// While the buffer is not cntl+d
	while ((buffer[cnt++] = getchar()) != EOF){
		if (cnt == bufferSz){
			bufferSz += BUF_INCR;
			// This changes the size
			char * temp = realloc(buffer, bufferSz);
			fprintf(stderr, "Increasing Buffer to %d\n", bufferSz);
			if (temp == NULL){
				return 1;
			}
			buffer = temp;
		}
	}

	buffer[cnt] = '\0';
	printf("%s\n", buffer);
	free(buffer);
}

int realloc_downsize_demo(){
	int *arr = (int *) calloc(SIZE, sizeof(int));
	// Init arry
	printf("Init array\n");
	for (int i = 0; i < SIZE; i++){
		arr[i] = i * SIZE;
		printf("arr[%d] = %d\n", i, arr[i]);
	}

	// Realloc down size
	puts("Reallocate down by 1");
	arr = (int *) realloc(arr, (SIZE - 1) * sizeof(int));

	for (int i = 0; i < SIZE-1; i++){
		printf("arr[%d] = %d\n", i, arr[i]);
	}

	// Realloc back up!
	puts("Reallocate back up by 1");
	arr = (int *) realloc(arr, SIZE * sizeof(int));

	for (int i = 0; i < SIZE; i++){
		printf("arr[%d] = %d\n", i, arr[i]);
	}
	free(arr);
	return 0;

	}
