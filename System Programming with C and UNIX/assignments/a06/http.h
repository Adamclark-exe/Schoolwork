typedef struct Request 
{
    enum Method {
        GET,
        POST,
        PUT,
        PATCH,
        DELETE
    } method;
    char uri[17];
    char message[17];
}Request;

typedef struct Response 
{
    enum status_code {
        NOT_FOUND = 404,
        INTERNAL_ERROR = 503,
        MOVED = 301,
        BAD_REQUEST = 400,
        SUCCESS = 200
    }status_code;

    char status_message[32];
}Response;

const char* method_names[] = {"GET", "POST", "PUT", "PATCH", "DELETE"};

const char* response_strings[] = {
    "Not Found",
    "Internal Server Error",
    "Moved Permanently",
    "Bad Request",
    "OK"
};