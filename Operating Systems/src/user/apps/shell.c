#include <blib.h>
#include <system.h>
#include <io.h>
#include <shell.h>
#include <helpers.h>

#define PROMPT "shell$ "


/* --------------------------------------------------- *
 * 'shell' runs an infinite loop  that prints a prompt *
 * to the user, reads in a command, parses the command *
 * and calls the corresponding function.               *
 * --------------------------------------------------- */
u8 shell([[gnu::unused]] char* arg) {
  //initialize pointers and open terminal memory
  i64 cmd_line = syscall(OPEN, CONSOLE);
  char character_buf[1024];
  char expanded_str[1024];
  u8 ret_val;


  while (1) {
    printf(PROMPT);
    u32 idx = 0;
    char working_char;

    //read in the terminal input
    while (1)
    {
      i64 result = syscall(READ, cmd_line , &working_char, 1);

      if (result < 0) {
        continue;
      }

      //"handles the "enter" key"
      if (working_char == '\n') {
      printf("\n");
      break;
      }
      
      printf("%c", working_char);
      character_buf[idx] = working_char;
      idx++;
    }
    character_buf[idx] = '\0'; //make it a valid string

    //get command
    char command[32];
    for (int i = 0; i < 1024; i++) {
      if (character_buf[i] != ' ') {
        command[i] = character_buf[i];
      } else {
        command[i] = '\0';
        break;
      }
    }

    //no command
    if (strlen(command) == 0)
    {
      continue;
    }
    
    //string expansion
    //reset expansion buffers
    for (int i = 0; i < 1024; i++)
    {
      expanded_str[i] = 0;
    }

    u32 null_idx = 0; //track where to put Null terminator
    for (u32 i = 0; character_buf[i] != '\0'; i++) {
      if (character_buf[i] == '$' && character_buf[i+1] == '?') { 
        char buff[4];
        u32 len = itoa(ret_val, buff);
        for (u32 j = 0; j < len+1; j++)
        {
          expanded_str[i] = buff[j];
          null_idx++;
          i++;
        }
      }else{
      expanded_str[null_idx] = character_buf[i];
      null_idx++;
      }
    }
    expanded_str[null_idx + strlen(expanded_str)] = '\0';
    
    if (str_cmp(command, "hello") == 0) {
      i64 tid = syscall(CREATE, hello, 1 ,expanded_str , (strlen(expanded_str)+1));
      syscall(RESUME, tid);
      ret_val = (u8)syscall(JOIN, tid);
    } else if (str_cmp(command, "echo") == 0) {
      i64 tid = syscall(CREATE, echo , 1 , expanded_str , (strlen(expanded_str)+1));
      syscall(RESUME, tid);
      ret_val = (u8)syscall(JOIN, tid);
    }else{
      printf("Unknown command\n");
    }
  }

  
  return 0;
}
