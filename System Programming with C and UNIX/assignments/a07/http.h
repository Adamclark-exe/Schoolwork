struct Request 
{
    enum method {
        GET,
        POST,
        PUT,
        PATCH,
        DELETE
    } method;
    char* uri;
    char* message;
}request;

struct Response 
{
    enum status_code {
        NOT_FOUND = 404,
        INTERNAL_ERROR = 503,
        MOVED = 301,
        BAD_REQUEST = 400,
        SUCCEESS = 200
    }status_code;
    char* body;
}response;

const char* method_names[] = {"GET", "POST", "PUT", "PATCH", "DELETE"};

const char* response_strings[] = {
    "Not Found",
    "Internal Server Error",
    "Moved Permanently",
    "Bad Request",
    "OK"
};