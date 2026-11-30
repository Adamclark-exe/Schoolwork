#include <blib.h>
#include <system.h>
#include <io.h>
#include <helpers.h>

/* --------------------------------------------------------------- *
 * 'echo' reads in a line of text from the UART and prints it.  It *
 * will  comtinue to do  so until the line  read from the  UART is *
 * empty (indicated  by a \n\n sequence) and  return the number of *
 * characters printed in this way.                                 *
 *                                                                 *
 * Alternatively, a  string passed  to echo through  the arg param *
 * should  be printed  to the  console, then  echo  should  return *
 * immediately and return 0.                                       *
 * --------------------------------------------------------------- */


u8 echo(char* arg) {
  //regular echo
  if (arg[4] != '\0') {
    char* text = arg+5;
    printf(text);
    printf("\n");
    return 0;
  }

  char character_buf[1024];
  i64 uart = syscall(OPEN, UART, 4);
  u32 total_char = 0;
  
  //interactive echo
  while (1)
  {
    u8 idx = 0;
    char working_char;
    while (1)
    {
      i64 result = syscall(READ, uart , &working_char, 1);

      if (result < 0) {
        continue;
      }

      //handles the "enter" key
      if (working_char == '\n') {
        break;
      }
      
      printf("%c", working_char);
      character_buf[idx] = working_char;
      idx++;
      total_char++;
    }

    if (idx == 0)
      {
        printf("\n");
        syscall(CLOSE, uart);
        return (u8)total_char;
      }
    
    character_buf[idx] = '\0';
    printf("\n%s\n", character_buf);
  }
}
