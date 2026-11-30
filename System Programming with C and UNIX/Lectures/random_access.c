
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 128
const char * demo_text = "demo.txt";
const char * demo_bytes = "demo.dat";

void rewinding(FILE* fd);
void seeking(FILE* fd);
void writing_text(FILE* fd);
void writing_bytes(FILE* fd);
void reading_bytes(FILE* fd);

struct CityData { 
	char name[20];
	size_t population;
	char state_code[3];
};
typedef struct CityData City;

void main(){
	// What does this file mode tell us / do? => read and write w/ truncation
	FILE* fd = fopen(demo_text, "w+"); 
	rewinding(fd); 		// 38
	seeking(fd);		// 65
	writing_text(fd);	// 98
	fclose(fd);

	fd = fopen(demo_bytes, "wb+");
	writing_bytes(fd);	// 110
	reading_bytes(fd);	// 125
	fclose(fd);

}

void rewinding(FILE* fd){
	char c;
	char buffer[MAX_BUFFER];
	char buffer_format[9];


	sprintf(buffer_format, "%%%ds", MAX_BUFFER-1);

	puts("Enter some text:");

	fgets(buffer, MAX_BUFFER, stdin); // actually what gets() is doing under the hood
	fprintf(fd, "buffer:%s\n", buffer);

	// Now lets go back to beginning!
	rewind(fd);
	//rewind moves the cusror (ptr) to the begining of the file

	// Print it all back out!
	puts("\nGo Back Through!");
	while((c = fgetc(fd)) != EOF){
		putchar(c);
	}
	puts("");

	rewind(fd); // Back to the beginning of the file
}

void seeking(FILE* fd){
	printf("position: %lu\n", ftell(fd)); //ftell gives the current location of the 

	fseek(fd, 0, SEEK_END); //go to the end of the file w/ and offsett of zero
	printf("end position:%lu\n", ftell(fd)); //returns 2 more instead of the end of the string because if the newline and EOF char

	puts("Hit enter to see the 7th position");
	getchar();

	fseek(fd, 7, SEEK_SET);//this is  literally rewind()
	printf("position: %lu\n", ftell(fd));
	printf("char: %c\n", fgetc(fd));

	puts("Hit enter to see the 2nd from last byte");
	getchar();
	fseek(fd, -2, SEEK_END);
	printf("position: %lu\n", ftell(fd));
	printf("char: %c\n", fgetc(fd));

	puts("Hit enter to see the 5th byte before now");
	getchar();
	fseek(fd, -5, SEEK_CUR);
	printf("position: %lu\n", ftell(fd));
	printf("char: %c\n", fgetc(fd));

	puts("Hit enter to see the 128th byte after beginning");
	getchar();
	fseek(fd, 128, SEEK_SET);
	printf("position: %lu\n", ftell(fd));
	printf("char: %c\n", fgetc(fd));

}

void writing_text(FILE* fd){
	size_t expected_writes = 1;
	size_t written = 0;
	char iu[] = "Indiana University!";
	written = fwrite(iu, sizeof(char), strlen(iu), fd); //casts the void pointer, set the size, set the length, assign the file
	fputc('\n', fd);
	printf("Wrote:%lu\n", written);

	int arr[] = {1, 2, 3};
	fwrite(arr, sizeof(int), 3, fd);
}

//adding a b after the letter, but before the '+' you enter bite mode, which pulls binary instead of ASCII
void writing_bytes(FILE* fd){

	City Detroit = {"Detroit", 633000, "MI"};
	City Bloomington = {"Bloomington", 79000, "IN"};
	City Boston = {"Boston", 653000, "MA"};

	City cities[] = {Detroit, Bloomington, Boston};
	City Indy = {"Indianapolis", 880000, "IN"};

	size_t wrote = fwrite(cities, sizeof(City), 3, fd);
	printf("Wrote Cities:%lu\n", wrote);
	wrote = fwrite(&Indy, sizeof(City), 1, fd);
	printf("Wrote Indy:%lu\n", wrote);
}

void reading_bytes(FILE* fd){
	City city;
	rewind(fd);
	while (!(feof(fd)) && fread(&city, sizeof(City), 1, fd) == 1) {  //sizeof provides jump logic 
		printf("City: %s, %s (Pop: %lu)\n", city.name, city.state_code, city.population); 
	}
}

