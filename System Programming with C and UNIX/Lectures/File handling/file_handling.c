/* file_handling.c - Demonstrate basic file handling
 * Author: Andrew Holland
*/

#include <string.h>
#include <stdio.h>

#define BUFF_SIZE 256

int read_file_demo();
void write_file_demo();
void file_modes_demo();

const char* read_file = "read.txt"; //const [TYPE] = CONSTANT (read only Variable)
const char* write_file = "write.txt";
const char* demo_file= "demo.txt";
const char* file_not_exist = "not_exist.txt";
const char* dir_above = "../read.txt";

void main(){
	read_file_demo();
	write_file_demo();
	file_modes_demo();
}

int read_file_demo(){
	const char* fn = read_file; // Should use 'const' on unchanging values
	FILE* fp = fopen(dir_above, "r"); 

	if (fp == NULL){ //will be null if file does not exist or any other error, dir_above is cheking the directoory above the read.txt file
		printf("%s does not exist\n", dir_above);
	}

	fp = fopen(fn, "r");
	if (fp == NULL){
		printf("%s does not exist\n", fn);
		return -1;
	}

	printf("first char: %c\n\n", fgetc(fp)); //fgetc grabs the first character in the file
	
	char buf[BUFF_SIZE]; //BUFF_SIZE = 256 char
	fgets(buf, BUFF_SIZE, fp); //fgets passes the pointer, the buffer size, then the file pointer. Reads until the newline character
	printf("buff:%s", buf); //this stops at the new line

	char out_buf[BUFF_SIZE];
	//if you want to return a pointer, use strcpy()
	strcpy(out_buf, fgets(buf, BUFF_SIZE, fp)); 
	printf("buff:%s", buf);
	printf("obuf:%s\n", out_buf);

	// QUESTION: Why bother with out_buf if its the same os buf?

	int num = 0;
	char question[20];
	int num2 = 0;
	int matched = 0;
	matched = fscanf(fp, "%d %20s", &num, question); //grabs an integer, and a string upto size 20
	printf("ctr:%d\n", matched); //2
	printf("num:%d\n", num); //42
	printf("qs?:%s\n\n", question); //why

	/*  Will it
		A) Match all variables 
		B) Match both ints
		C) Match one int, one string
		D) Match nothing 

		//only matches on the first int, and the question is retained from the last scan
	*/
	matched = fscanf(fp, "%d %d %20s", &num, &num2, question);
	printf("ctr:%d\n", matched);
	printf("num:%d\n", num);
	printf("qs?:%s\n", question);
	printf("num2:%d\n", num2);

	fclose(fp);

	fp = fopen(fn, "r");
	char c;
	while((c = fgetc(fp)) != EOF){//while(!feof(fp)){ <<also valid with breaks
		putchar(c);
	}

	//prints fin when end of file is reached
	feof(fp) ? puts("fin") : puts("more!!!!");

	fclose(fp);
	return 0;
}


void write_file_demo(){
	FILE* fd; // Also called "file descriptors"
	const char* fname = write_file;
	int c = 0;


	// Write to a file
	fd = fopen(fname, "w");
	c = fputc(42, fd); //returns what was written
	c == 42 ? puts("wrote 42!") : puts("didn't write");
	fclose(fd);

	printf("1| run `cat %s`\nThen hit enter to continue...", fname);
	getchar();

	// Writing to the same file
	fd = fopen(fname, "w");
	fputs("welpwelp", fd);
	fclose(fd);

	// Do you see what happened to '*'? 
	printf("2| run `cat %s`\nThen hit enter to continue...", fname);
	getchar();

	fd = fopen(fname, "w"); //=> write mode truncates(clears file, then writes) the existing data
	fputs("help", fd);
	fclose(fd);

	// Will it just say 'help' or 'helpwelp'? == help
	printf("3| run `cat %s`\nThen hit enter to continue...", fname);
	getchar();

	fd = fopen(fname, "a"); //=> appending move the pointer to the end of the file
	fputs("welp", fd);
	fclose(fd);

	// Will it just say 'welp' or 'helpwelp'?  == helpwelp
	printf("4| run `cat %s`\nThen hit enter to continue...", fname);
	getchar();

	fd = fopen(fname, "w");
	fprintf(fd, "%d %s %f\n", 120, "Hello!", 4.2);
	fclose(fd);
	printf("5| run `cat %s`\nThen hit enter to continue...", fname);
	getchar();
}

void print_file(FILE* fp){
	char c;
	while((c = fgetc(fp)) != EOF){
		putchar(c);
	}
	puts("");
}

void file_modes_demo(){
	FILE* fd; // Also called "file descriptors"
	fd = fopen(demo_file, "w");
	fputs("demonstrate file modes", fd);
	print_file(fd);
	fclose(fd);

	// 'r' try writing
	// QUESTION: What will happen when we write on 'read' mode? == It doesn't write
	fd = fopen(demo_file, "r");
	fputs("Write on 'read' mode?", fd);
	print_file(fd);
	fclose(fd);

	// 'r+' on existing file == "+" enables reading and writing depending on which mode, r+ enables read and replace (no truncation), the file must exist
	fd = fopen(demo_file, "r+");
	fputs("r+\n", fd); 
	print_file(fd);
	// What do you think it looks like?
	fclose(fd);
	
	// 'a' try reading ==  -1 since it doesn't have read privelidges
	fd = fopen(demo_file, "a");
	printf("a:%d\n", fgetc(fd)); // Why that value?
	print_file(fd); 
	fclose(fd);

	// 'a+' try reading == returns r 
	fd = fopen(demo_file, "a+");
	printf("a+ char = %c\n", fgetc(fd)); //Why that value?
	fclose(fd); 

	// 'w' try reading == returns -1
	fd = fopen(demo_file, "w");
	printf("w:%d\n", fgetc(fd));
	print_file(fd); // Remember truncation?
	fclose(fd);

	// 'w+' try reading == this truncates still (everything gets deleted)
	fd = fopen(demo_file, "w+");
	printf("w+ char = %d\n", fgetc(fd)); // truncate now?
	fclose(fd); 
	// We'll talk about rewind() next lecture
}
