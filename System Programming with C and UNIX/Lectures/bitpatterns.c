/* icex-bitpatterns.c - Template code to work with bit patterns
*/

#include <stdio.h>
#include <string.h>

#define EXECUTE (1 << 0)
#define READ (1 << 1)
#define WRITE (1 << 2)
#define ADMIN (1 << 3)

void printBinary(char * tag, unsigned char n);
void bitPatterns();
void bitMasking();

unsigned char setBits(unsigned char target, unsigned char mask);
unsigned char clearBits(unsigned char target, unsigned char mask);
unsigned char toggleBits(unsigned char target, unsigned char mask);
unsigned char extractBits(unsigned char target, unsigned char mask);
unsigned char checkBits(unsigned char target, unsigned char mask);
unsigned char extractShiftBits(unsigned char target, unsigned mask, int shift);

int main(){
	bitPatterns();
	bitMasking();
	return 0;
}

void printBinary(char * t, unsigned char n){
	char buf[strlen(t) + 1];
	strcpy(buf, t);
	strcat(buf, ":");
	const char * tag = buf;

	printf("%-6s%3d\n", tag, n);
	for (int i = 7; i >= 0; i--){
		printf("%d", (n >> i) & 1);
		printf( i == 4 ? " " : "");
	}
	puts("");
}

void bitPatterns(){
	unsigned int a = 10;
	unsigned int b = 12;
	unsigned int tmp = b;
	puts("############# Bitwise Assignments  ############");
	// Make the following assignment shorthands
	tmp &=b;
	tmp |= a;
	tmp ^= a;
	// assign tmp the value of tmp anded with b
	// assign the value of tmp the or of a
	// assign tmp the value of tmp xor'd with a

	puts("############# Bit Patterns / Techniques ############");

	unsigned char n = 26;
	printBinary("n", n);

	/* Check bit:
	Checks what is set at the p-th position
	*/
	n = (1 & (n>>=1));
	n = (1 & (n>>3));
	printBinary("check@2", n );
	printBinary("check@4", n );

	/* Set a bit
	* Figure out how to set the pth bit to 1
	* Start with p = 1, p = 2, then think about p = 7, etc
	* Note: you can run the operations without updating n
	* ex: printBinary("n and 42", n & 42); which prints the change but doesn't update 'n'
	*/
	 printBinary("n set 1", n | (1<<1));
	 printBinary("n set 2", n | (n<<2) );
	 printBinary("n set 7", n | (n<<7) );

	/* Clear a bit: 
	We want this pth bit to be zero 
	n AND of NOT of 1 shifted by p
	*/
	printBinary("n", n);
	printBinary("n clr 1", n & ~(1<<1));

	/* Flip a bit: 
	* Devise how to toggle a bit at any position
	* HINT: What should it mean if we flip a bit twice? 
	//self inverse property
	*/
	printBinary("n", n);
	printBinary("flip@2", n ^ (1<<1));
	printBinary("flip@3", n ^ (1<<2));

}



void bitMasking(){
	/* This is when we have a "mask".
	The mask is hiding values we do/dont care about
	1) Magic Wand is masking images 
	2) Network IP address (CIDR)
	3) Permission handling
	were applying the techniques to whole numbers
	*/
	puts("\n############# Bit Masking ############");
	unsigned char x = 42;
	unsigned char y = 15;
	printBinary("target(x)", x);
	printBinary("mask(y)", y);
	printBinary("y set x", setBits(x,y));
	printBinary("y clr x", clearBits(x,y));
	printBinary("y tog x", toggleBits(x,y));
	printBinary("y ext x", extractBits(x,y));
	printBinary("y chk x", checkBits(x,y));

	unsigned int z = 0;
	unsigned int permissions = EXECUTE | READ;
	printBinary("y set x", setBits(z,permissions));

}

unsigned char setBits(unsigned char target, unsigned char mask){
	return 1;
}
unsigned char clearBits(unsigned char target, unsigned char mask){
	return 1;
}
unsigned char toggleBits(unsigned char target, unsigned char mask){
	return 1;
}
unsigned char extractBits(unsigned char target, unsigned char mask){
	return 1;
}
unsigned char checkBits(unsigned char target, unsigned char mask){
	return 1;
}
unsigned char extractShiftBits(unsigned char target, unsigned mask, int shift){
	return 1;
}
