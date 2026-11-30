#include <blib.h>
#include <system.h>
#include <helpers.h>
#include <io.h>

/* --------------------------------------------------------------- *
 * 'hello' prints "Hello, <text>!\n" where <text> is the contents  *
 * following  "builtin_hello "  in  the  
  * argument  and  returns 0. *
 * If  no  text exists,  print  an  error  and return  1  instead. *
 * --------------------------------------------------------------- */
u8 hello(char* arg) {

  char* text = arg + 6;

  if (str_cmp(arg, "hello") == 0)
  {
    printf("Error - bad argument\n");
    return 1;
  }else{
    printf("Hello, ");
    printf(text);
    printf("!\n");
  }
  return 0;

  
}
