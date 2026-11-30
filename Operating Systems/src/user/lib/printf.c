#include <blib.h>
#include <system.h>
#include <io.h>

/*  printf - This function takes a format string and optional arguments from   *
 *           the caller and prints the text to the default output device after *
 *           processing any additional arguments to convert them into strings. *
 *           The function ends on encountering a '\0' character in the format  *
 *           string.                                                           *
 *  @format - char*  A buffer containing the printable text, as well as any    *
 *                   format characters corresponding with optional arguments   *
 *  @...    - Any    Optional arguments which may be of any type, processed    *
 *                   using the `variadic arguments` gcc feature.               *
 *  @return - u32    Number of characters printed.                             */
u32 printf(const char* format, ...) {
 //get the Uart using the CONCOLE MACRO => "uart"
  i64 handle = syscall(OPEN, CONSOLE);

  //list of va-args & create length watcher for return
  va_list ap;

  //enables access to variadic function arguments
  //va_start(ap, format);

  //number of characters written
  u32 write_len = 0;

  //go through each format specifier and it's respective variadic argument
  for (va_start(ap, format); *format != '\0'; format++) {
    if (*format == '%') {
      format++;
      //check specifier
      switch (*format) {
        case 'd': {
          i32 arg = va_arg(ap, i32);
          char buffer[12];
          u8 buf_ssi = 0;
          u8 temp_ssi = 0;

          //handle the 0 integer
          if (arg == 0) {
            syscall(WRITE, handle, "0", 1);  //replace these with writes
            write_len += 1;
          }
          
          //handle negative integers & all other integers
          char temp[12];
          u32 absolute_val;
          if (arg < 0) {
            
            //handle the sign
            buffer[0] = '-';
            buf_ssi++;

            //absolute value
            absolute_val = (u32)(arg * -1);
          } else{
            absolute_val = (u32) arg;
          }
            
            while (absolute_val != 0) {
              temp[temp_ssi++] = (u32)'0' + (char)(absolute_val % 10);
              absolute_val /= 10;
            }

            //reverse temporary buffer
            while (temp_ssi > 0) {
              buffer[buf_ssi++] = temp[temp_ssi-1];
              temp_ssi--;
            }

            write_len += buf_ssi;
          
          syscall(WRITE, handle, buffer, buf_ssi);
          break;
        }
        case 'x': {
          u32 arg = va_arg(ap, u32);
          char buffer[12];
          char hex_buff[12];
          u8 buf_ssi = 0;
          u8 xbuf_ssi = 0;

          //handle prefix
          buffer[0] = '0';
          buf_ssi++;
          buffer[1] = 'x';
          buf_ssi++;

          //handle 0 hex number
          if (arg == 0)  {
            buffer[buf_ssi] = '0';
            buf_ssi++;
            syscall(WRITE, handle, buffer, buf_ssi);
            write_len += buf_ssi;
            break;
          }

          //hexadecimal string conversion
          while (arg != 0)  {
            u8 digit = (u8)(arg % 16);
            if (digit < 10)
            {
              hex_buff[xbuf_ssi++] = ('0' + digit);
            } else
            {
              hex_buff[xbuf_ssi++] = ('a' + digit - 10);
              
            }
            arg /= 16;
          }

          while (xbuf_ssi > 0)  {
            buffer[buf_ssi++] = hex_buff[--xbuf_ssi];
          }

          syscall(WRITE, handle, buffer, buf_ssi);
          write_len += buf_ssi;
          break;
        }
        case '%': {
          syscall(WRITE, handle, "%", 1);
          write_len += 1;
          break;
        }
        case 'c':{
          char c = (char)va_arg(ap, int);
          syscall(WRITE, handle, &c, 1);
          write_len++;
          break;
        }
        case 's': {
          char* str = va_arg(ap, char*);
          u8 strbuf_ssi = 0;

          // Null String Safety
          if (str == NULL) {
            str = "(null)";
          }

          strbuf_ssi = 0;
          while(str[strbuf_ssi] != '\0') {
            strbuf_ssi++;
          }

          syscall(WRITE, handle, str, strbuf_ssi);
          write_len += strbuf_ssi;
          break;
        }
      }
    } else {     
      syscall(WRITE, handle, format, sizeof(char));
      write_len += 1;
    }
  }

    va_end(ap);
    
    return write_len;
}
