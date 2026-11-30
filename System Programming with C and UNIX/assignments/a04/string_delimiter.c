/* string_delimiter.c - Assignment 04
 * Author: Adam Clark
 */

 #include <stdio.h>
 #include <string.h>
 #include <stdlib.h>
 
 int check_delimiter(char delimiter_character) {
     if (delimiter_character < 32 || delimiter_character > 126 || delimiter_character == EOF) {
         puts("INVALID_DELIMITER_CHARACTER");
         return 1;
     }
     
     if (delimiter_character == '\0') {
         puts("INVALID_DELIMITER_LENGTH");
         return 1;
     }
     
     return 0; 
 }
 
 int main() {
     char delimiter_character;
     char delimiter_text[256];
     int delimiter_count = 0;
     int string_count = 0;
     char *arr[10];
     int index = 0;
     char* delimiter_text_copy;
     int string_length;
     
      // trying fgets instead here instead
     scanf("%c", &delimiter_character);
     fgets(delimiter_text, 256, stdin);
     
     delimiter_text_copy = delimiter_text;
     string_length = strlen(delimiter_text_copy);

     // Check delimiter validity
     if (check_delimiter(delimiter_character) != 0) {
         return 1;
     }
     
     // Create a string containing just the delimiter character
     char delim_string[2];
     delim_string[0] = delimiter_character;
     delim_string[1] = '\0';
     
     // Deal with starting token
     char* token = strtok(delimiter_text, delim_string);
     
     // Print each token
     while (token != NULL) {
        char* token_cpy = strcpy((char*)malloc(sizeof(token)), token);
        arr[index] = token_cpy;
        printf("%s\n", token);
        token = strtok(NULL, delim_string);
        index++;
        string_count++;
     }

    
     printf("Input length: %i\n", string_length);
     printf("Delim count: %i\n", delimiter_count);
     printf("String count: %i\n", string_count);
     
     for (int i = 0; i < index; i++)
     {
        printf("%s", arr[index]);
        free(arr[index]);
     }
    
     return 0;
 }