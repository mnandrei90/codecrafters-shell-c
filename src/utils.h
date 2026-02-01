#ifndef UTILS_H
#define UTILS_H

#ifdef _WIN32
    #define PATH_SEP "\\"
    #define PATH_LIST_SEP ";"
#else
    #define PATH_SEP "/"
    #define PATH_LIST_SEP ":"
#endif

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr)[0])
#define MAX_ARGS 4096

typedef enum {
    STATUS_SUCCESS,
    STATUS_ERROR
} return_status;

#endif
