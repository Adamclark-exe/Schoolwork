#include <stdio.h>
#include <string.h>

void set_secret_password() {
    char password[32];
    strcpy(password, "SuperSecret123!");
}

void leak_uninitialized_memory() {
    char buffer[32];
    printf("Leaked buffer contents: '%s'\n", buffer);
}

int main() {
    set_secret_password();     // puts secret on stack
    leak_uninitialized_memory(); // reuses the stack, but doesn't zero it
    return 0;
}

