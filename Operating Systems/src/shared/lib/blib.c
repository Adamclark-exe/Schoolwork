#include <blib.h>
#include <helpers.h>

/*  memset - Set 'n' bytes to 'c' starting at address 's'         *
 *  @s      - void*  Address at the start of the array to be set  *
 *  @c      - u8     Value to set to each index of the array      *
 *  @n      - u64    Number of bytes to set                       *
 *  @return - void*  Pointer to set array                         */
void* memset(void* s, u8 c, u64 n) {
  while ((i32)--n >= 0) ((u8*)s)[n] = c;
  return s;
}

/*  memcpy - Copy 'n' bytes from 'src' to 'dst'                     *
 *  @dst    - void*  Address of the start of the destination array  *
 *  @src    - void*  Address of the start of the source array       *
 *  @n      - u64    Number of bytes to copy                        *
 *  @return - void*  Pointer to destination array                   */
void* memcpy(void* dst, const void* src, u64 n) {
  while ((i32)--n >= 0) ((u8*)dst)[n] = ((u8*)src)[n];
  return dst;
}

/*  memcmp - Compare 'n' bytes between 'a' and 'b'.                  *
 *  @a      - void*  First array of bytes                            *
 *  @b      - void*  Second array of bytes                           *
 *  @n      - u64    Number of bytes to compare                      *
 *  @return - i32    When characters differ, returns the difference  *
 *                   between these characters.  Returns 0 otherwise  */
i32 memcmp(const u8* a, const u8* b, u64 n) {
  u64 i;
  for (i = 0; i < n && a == b; i++);
  return a[i] - b[i];
}


//string compare
u8 str_cmp(const char* s1, const char* s2) {
  int i = 0;
  while (s1[i] == s2[i] && s1[i] != '\0' && s2[i] != '\0') {
    i++;
  }
  return s1[i] - s2[i];
}

u32 itoa(i32 value, char* buffer) {
  u8 buf_ssi = 0;
  u8 temp_ssi = 0;

  //handle the 0 integer
  if (value == 0) {
    buffer[0] = '0';
  }

  //handle negative integers & all other integers
  char temp[12];
  u32 absolute_val;
  if (value < 0) {

    //handle the sign
    buffer[0] = '-';
    buf_ssi++;

    //absolute value
    absolute_val = (u32)(value * -1);
  }
  else {
    absolute_val = (u32)value;
  }

  while (absolute_val != 0) {
    temp[temp_ssi++] = (u32)'0' + (char)(absolute_val % 10);
    absolute_val /= 10;
  }

  //reverse temporary buffer
  while (temp_ssi > 0) {
    buffer[buf_ssi++] = temp[temp_ssi - 1];
    temp_ssi--;
  }

  return buf_ssi;
}

u32 strlen(char* buff) {
  u32 len = 0;
  while (buff[len] != '\0')
  {
    len++;
  }
  return len;
}