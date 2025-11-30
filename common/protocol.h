#ifndef PROTOCOL_H
#define PROTOCOL_H

#define BUFFER_SIZE 4096
#define MAX_USERNAME 50
#define MAX_PASSWORD 50
#define MAX_EMAIL 100
#define MAX_MESSAGE 500

// Request types
typedef enum {
    REQ_REGISTER = 1,
    REQ_LOGIN,
    REQ_SET_LEVEL,
    REQ_GET_LESSONS,
    REQ_GET_LESSON,
    REQ_LOGOUT
} RequestType;

// Response codes
typedef enum {
    RESP_SUCCESS = 200,
    RESP_CREATED = 201,
    RESP_BAD_REQUEST = 400,
    RESP_UNAUTHORIZED = 401,
    RESP_FORBIDDEN = 403,
    RESP_NOT_FOUND = 404,
    RESP_CONFLICT = 409,
    RESP_SERVER_ERROR = 500
} ResponseCode;

// English levels
typedef enum {
    LEVEL_BEGINNER = 1,
    LEVEL_INTERMEDIATE = 2,
    LEVEL_ADVANCED = 3
} EnglishLevel;

// Request structure
typedef struct {
    RequestType type;
    int userId;
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
    char email[MAX_EMAIL];
    int level;
    int lessonId;
} Request;

// Response structure
typedef struct {
    ResponseCode code;
    char message[MAX_MESSAGE];
    char data[BUFFER_SIZE];
} Response;

#endif
