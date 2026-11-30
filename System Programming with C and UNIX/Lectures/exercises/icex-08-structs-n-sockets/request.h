// Import Guards 
#ifndef __DATA_H__ 
#define __DATA_H__

// Make a method enum that contains GET and POST
enum Method {GET, POST, DELETE};
//(under the hood these are just integers)
// Add a typedef for your enum and name it Method
typedef enum Method method;

typdef struct Request Request;
// Add a char*[] to hold your enum string values
char* method_strings[] = {"GET", "POST"}, "DELETE";
/* Add a struct named Request that contains the following members
* - uri:a string of size 256
* - method: your method enum
*/
union u {float f, char c}; //this would chang the size of the Request Object since it is assigned the size of its largest member

struct Request {
    char uri[256]
    Method method
    //union u
};
#endif
