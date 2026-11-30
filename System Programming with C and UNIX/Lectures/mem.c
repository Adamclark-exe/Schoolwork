/* mem.c - Demonstrate some memory optimizations
*/ 

#include <stdio.h>
#include <string.h>

void intern_demo();
char *intern(const char *str);
void string_pooling_demo();
void bitfield_justification();
void bitfield_demo();
void packed_struct_demo();
void default_struct_demo();

int main() {
	bitfield_justification();
	bitfield_demo();
	default_struct_demo();
	packed_struct_demo();
	string_pooling_demo();
	intern_demo();
    return 0;
}

struct Flags {
	// type field_name : bit_width
	// Remember bit_width indicates total values allowed
	// EX: bit_width 4 = 2^4 = 16 values

    unsigned int is_visible : 1;
    unsigned int is_enabled : 1;
    unsigned int error_code : 4;
    unsigned int  : 26;// unnamed bitfield 
	// Typically use unnamed fields for manual alignment
    // unsigned int bang : 99;

};
typedef struct Flags Flags;

void bitfield_justification(){
	puts("\n##### Bitfield Justification");
	// We intend to use these values as flags (on/off) or very small value
	unsigned int is_enabled = 0;
	unsigned int is_visible = 1;
	unsigned int some_code = 4; 
	printf("size of (uint) = %zu bytes\n", sizeof(unsigned int));
	printf("size of (char) = %zu byte\n", sizeof(char));
}

void bitfield_demo(){
	puts("\n##### Bit Fields");
	// You can store multiple values in the same size of a integer! 
	printf("sizeof(int): %zu\n", sizeof(int));
	printf("sizeof(Flags): %zu\n", sizeof(Flags));
	Flags f = {0,1,7};

	// Be concious of size
	//f.error_code = 999999;
	//for (int i = 0; i < 15; i ++){ f.error_code += 1;};

	printf("\nis_visible: %u\n", f.is_visible);
	printf("is_enabled: %u\n", f.is_enabled);
	printf("error_code: %u\n", f.error_code);

	f.error_code >>= 4;
	printf("\nerror_code: %u\n", f.error_code);

	f.is_visible = f.is_enabled & ~f.error_code;
	printf("is_visible: %u\n", f.is_visible);
	printf("is_enabled: %u\n", f.is_enabled);
}

struct Alpha {
	char a;
	int b; 
	short c;	
};

struct Beta {
	int b; 
	char a;
	short c;	
};

struct Charlie {
	char a;
	short c;	
	int b; 
};

void default_struct_demo(){
	puts("\n##### Default Struct");
	printf("sizeof(char): %zu\n", sizeof(char));
	printf("sizeof(short): %zu\n", sizeof(short));
	printf("sizeof(int): %zu\n", sizeof(int));

	puts("\nStructs");
    printf("Size of Alpha: %zu\n", sizeof(struct Alpha ));
    printf("Size of Beta: %zu\n", sizeof(struct Beta ));
    printf("Size of Charlie: %zu\n", sizeof(struct Charlie ));
}

struct PaddedAlpha{
	char a;
	char pad1[3];
	int b;
	short c;
	char pad2[2];
};

#pragma pack(1) // pack to 1 byte aligned data
struct PackedAlpha {
	char a;
	int b; 
	short c;	
};
void packed_struct_demo(){
	puts("\n##### Packed Struct");
	printf("Size of Alpha: %zu\n", sizeof(struct Alpha));
	printf("Size of PaddedAlpha: %zu\n", sizeof(struct PaddedAlpha));
    printf("Size of PackedAlpha: %zu\n", sizeof(struct PackedAlpha));
}
#pragma pack() // re-enable default padding


void string_pooling_demo(){ // Also call 'String Interning'
	puts("\n##### String Pooling / String Interning");
	char *s0 = "demo";
	char *s1 = "demo";
	char s2[] = "demo";

	printf("s0:%s\n", s0);
	printf("s1:%s\n", s1);
	s0 == s1 ? puts("s0 == s1") : puts("s0 != s1");

	puts("");
	printf("s2:%s\n", s2);
	s0 == s2 ? puts("s0 == s2") : puts("s0 != s2");
	s1 == s2 ? puts("s1 == s2") : puts("s1 != s2");

	printf("s1:%s (%p)\n", s1, s1);
	printf("s2:%s (%p)\n", s2, s2);

	puts("\nNow lets make another string literal...");
	char *s3 = "demo";
	printf("s0:%s (%p)\n", s0, s0);
	printf("s1:%s (%p)\n", s1, s1);
	printf("s3:%s (%p)\n", s3, s3);
	s3 == s0 ? puts("s3 == s0") : puts("s3 != s0");
	s3 == s1 ? puts("s3 == s1") : puts("s3 != s1");
	s3 == s2 ? puts("s3 == s2") : puts("s3 != s2");
}

void intern_demo(){
	puts("\n##### Interning Strings");
	char *a = intern("HTTP 1.1 GET /index.html");
    char *b = intern("HTTP 1.1 GET /index.html");
    char *c = intern("HTTP 1.1 POST /index.html");
	char *d = "HTTP 1.1 GET /index.html";
	char e[] = "HTTP 1.1 GET /index.html";

	char *foo = intern("foo");
	char *bar = intern("bar");
	//char *baz = intern("baz");
	//char *buzz = intern("buzz");


    printf("a = %s (%p)\n", a, a);
    printf("b = %s (%p)\n", b, b);
    printf("c = %s (%p)\n", c, c);
    printf("d = %s (%p)\n", d, d);
    printf("e = %s (%p)\n", e, e);

	a == b ? puts("a == b") : puts ("a != b");
	b == c ? puts("b == c") : puts ("b != c");
	a == c ? puts("a == c") : puts ("a != c");
	b == d ? puts("b == d") : puts ("b != d");
	b == e ? puts("b == e") : puts ("b != e");
}

#define MAX_POOL_SIZE 4
char *string_pool[MAX_POOL_SIZE];
static size_t pool_count = 0;

char *intern(const char *str) {
    // Search for matches
    for (size_t i = 0; i < pool_count; i++) {
        if (strcmp(string_pool[i], str) == 0) {
            return string_pool[i]; // the matched string
        }
    }

    if (pool_count >= MAX_POOL_SIZE) { // If not found add to pool
        fprintf(stderr, "String pool overflow (%s)!\n", str);
        return strdup(str); // Simply return the original string
    }

    char *copy = strdup(str);
    string_pool[pool_count++] = copy;
    return copy;
}
