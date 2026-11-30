/* tatk.c - demonstrate side channel timing attack
*/

#include <stdio.h>
#include <string.h>

#include "mytime.h"

#define PASSWORD "somepassword"

int my_compare(const char *input, const char *password){
	for (size_t i = 0; i < strlen(password); i++) {
        if (input[i] != password[i]) {
            return 0;
        }
		// Simulating crytographic operations with waits
		force_sleep(0, 50000000);
    }
    return 1;
}

int main(int argc, char* argv[]) {
	if (argc != 2) {
        printf("Usage: %s <guess>\n", argv[0]);
        return 1;
    }
	start_timer();
	int res = my_compare(argv[1], PASSWORD);
	stop_timer("my_compare");
	res == 1 ? puts("match!") : puts("no match");

    return 0;
}

