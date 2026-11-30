/* type_aliases.c - explain enums (enumerations), and typedefs
 * Ways to define a custom type aliases / synonyms
*/

#include <stdio.h>

void demo_typedef();
void demo_enum();

void main(){
	demo_typedef();
	demo_enum();
}

void demo_typedef(){
	puts("\n##### Typedef demo #####");
	// create our custom type alias
	typedef char * string;
	//create an alias for char * called string
	string str = "hello typedefs!\n"; // we can assign it just as string now!
	printf("str:%s", str);

	typedef int student_id; // Maybe you have specific criteria / idea for variable
	student_id sid = 1;
	printf("sid: %d\n", sid);

	// Will the following? Why?
	// A) Stop at compile time 	B) Crash 
	// C) Print out 1			D) Print out 0 
	int n = 1;
	printf("sid == n -> %d\n", sid == n); //returns 1

}

void demo_enum(){
	puts("\n##### Enum demo #####");

	// Really enum is just a typedef for ints with some ordering
	// enum first ID starts at 0 (by default) 
	enum Days { SUN, MON, TUE, WED, THR, FRI, SAT};
	// enum Days { 0, 1, 2, 3, 4, 5, 6} under the hood
	// You can use the elements like normal math operators / comparisons
	for (enum Days day = SUN; day < SAT; day++){
		printf("day %d\n", day); // printing the element is just the int (no tostring)
	}

	printf("SUN > SAT?\t%d\n", SUN > SAT);
	printf("SUN < SAT?\t%d\n", SUN < SAT);
	printf("SUN == SUN?\t%d\n", SUN == SUN);


	// Defalt starts at 0, can change or assign any other value
	// identifiers must be unique, values don't have to be
	enum Months { // 1..12
		JAN = 1, FEB, MAR, APR, MAY
	};

	const char *monthName[] = {"", "Jan", "Feb", "Mar", "Apr", "May"};
	for (enum Months month = JAN; month < MAY; month++){
		printf("%2d%11s\n", month, monthName[month]);
	}

	enum Status {
		SUCCESS=0,
		//SUCCESS=2 this is a compile error
		FAILURE=1, // Notice we have multiple with value 1
		UNKNOWN=1, // Idetifiers must be unique, values don't have to be
		PENDING=2
	};
	typedef enum Status Status;

	Status status = UNKNOWN; // we can assign it with just Status now instead of enum Status status
	printf("status: %d\n", status);
	status = SUCCESS;
}
