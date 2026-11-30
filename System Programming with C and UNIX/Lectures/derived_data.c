/* derived_data.c - "structures" demonstrations, 'derived data types', we define them based on other types
structs are assigned memeory for each variable declared primitive types: int, float, char, *
*/

#include <stdio.h>

#define CARDS 52
#define FACES 13
void cardMagic();
void employees();
void demo_struct();
void unions();


//objects don't exist in C


void main(){
	demo_struct(); // basics, dot notation
	//employees(); //self-referential, initialization, anon structs
	//cardMagic(); // struct ptrs, arrow notation, 
	//unions(); // union
}

//This is an "object"
void demo_struct(){
	puts("\n##### Structs #####");
	struct simple { 
		char c;
		double d;
		int i;
	} C; //quick declaration of the variable (shorthand)

	//quick init if you follow order of struct declaation
	struct simple A = {'a', 2.0, 3}; //c, d, i
	struct simple B = {'a', 2.0, 3};

	//dot notation to get items from a structure
	printf("A = {%c, %lf, %d}\n", A.c, A.d, A.i);
	printf("B = {%c, %lf, %d}\n", B.c, B.d, B.i);

	C.c = 'c'; C.d = 3.0; C.i = 1; // We can use the variable declared in struct definition
	printf("C = {%c, %lf, %d}\n", C.c, C.d, C.i);

	// Will the following be 1 or 0?
	// printf("%d\n", A == B);
	// while true, C does not have built in struct comparison, so we need to compare each variable in the struct.
	// printf("%d\n", A == C);
}


void employees(){
	puts("\n##### Employees #####");
	struct employee {
		// You can say employee has 8 members 
		const int id;
		char givenName[20]; // AKA first name
		char familyName[20]; // AKA last name
		char nickName[20];
		int age;
		// Structs can be 'self-referential'
		struct employee* managerPtr;

		// You can nest anon structs
		// Access it the same way employee.HourlyWage
		struct {// Normally used to group similar members
			double HourlyWage;
			double OvertimeHours;
		};
	};

	typedef struct employee Employee;
	Employee andrew = {42, "Andrew", "Holland"};
	// Will it compile? 
	printf("%s %s (%d)\n", andrew.givenName, andrew.familyName, andrew.id);

	// Will this compile? 
	printf("Also called %s", andrew.nickName);

	// Will this run? Age is uninit? 
	printf("aged %d\n", andrew.age);

	
	/*
	Lets do comparisons!
	You CANNOT directly compare structs! (== !=)
	Need to define your own comparisons

	kurt:   [id|first|last|...| |overtime]
	andrew: [id|first|last|...| |overtime]
	when allocated we can have empty vars!
	kurt [2|kurt|seiffert|NULL|NULL|0|...]

	Employee kurt = {2, "Kurt", "Seiffert"};
	Employee clone = {2, "Kurt", "Seiffert"};

	// Will this be 1 or 0?
	printf("%d\n", kurt == andrew);
	// Will this be 1 or 0?
	printf("%d\n", kurt == clone);
*/
}


void cardMagic(){
	puts("\n##### Cards #####\n");
	// define a struct, tag "card"
	// Memory: [char *| char *]
	struct card {
		// Card has two members: face and suit
		const char *face;
		const char *suit;
	}; //myCard, deck[52], *cardPtr; // omit first ';', this would declare the vars 

	// Typedefs!
	// Typedef is basically an alias for your struct (look above!)
	// instead of struct card we can just use Card
	typedef struct card Card;

	// Anonymous / "untagged" struct
	struct {
		const char *face;
		const char *suit;
	} anon1, anon2;
	
	//struct declaration! struct <tag> var
	Card myCard;
	Card deck[CARDS];
	Card *cardPtr;

	// init values are in order based on structs definition!
	Card threeOfHearts = {"Three", "Hearts"};

	// Accessing the values
	printf("dot: %s of %s\n", threeOfHearts.face, threeOfHearts.suit);

	// Pointers to structs!
	cardPtr = &threeOfHearts;
	printf("->: %s of %s\n", cardPtr->face, cardPtr->suit);

	// What will happen, error or bad data?
	//printf("d2: %s of %s\n", cardPtr.face, cardPtr.suit);

	// Pointer deref
	printf("deref: %s of %s\n", (*cardPtr).face, (*cardPtr).suit);

	Card newCard;
	Card newDeck[CARDS];
	Card *newCardPtr;

	// Fill the deck
	const char *faces[] = {"Ace", "Deuce", "Three", "Four", "Five",
	"Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King"};

	const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};

	for (size_t i = 0; i < CARDS; ++i){
		deck[i].face = faces[i % FACES];
		deck[i].suit = suits[i / FACES];
	}

	// Print the deck
	for (size_t i = 0; i < CARDS; ++i){
		printf("%5s of %-8s%s", deck[i].face, deck[i].suit, (i + 1) % 4 ? " " : "\n");
	}
}

void unions(){
	puts("\n##### Unions #####\n");
	/* Unions are like structs EXCEPT
	 * 1) Only assign memory to the largest variable declared
	 * 2) Only utilizing one member at a time
	*/

	/* union named number
	Assuming 4 byte ints and 8 byte doubles
	Struct would assign 12 bytes
	Union will assign 8
	*/
	union number {
		int x;
		double y;
	}demo;

	demo.x = 100;
	printf("sizeof(demo)=%lu\n",sizeof(demo));
	// Why was it that size?

	printf("int: %d\ndbl: %.2lf\n\n", demo.x, demo.y);
	// Note: accessing the non-most recent write is technically undefined behaviour
	// Results may vary from run to run
	// This is just a demo that the data is not utilized
	// Project / real C code should not follow this exact refrence pattern

	demo.y = 100;
	printf("int: %d\ndbl: %.2lf\n\n", demo.x, demo.y);
	printf("sizeof(demo)=%lu\n",sizeof(demo));
	// Did the size change? Why or why not?
	
}
