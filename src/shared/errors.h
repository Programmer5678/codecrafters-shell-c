#ifndef ERROR_H
#define ERROR_H

#define CHECK(return_code) do { \
    int rc = (return_code); \
    if (rc != ERR_OK) \
        return rc; \
} while(0)

typedef enum {
    ERR_OK = 0,
    ERR_FAIL = 1
} ErrorCode;

#endif // ERROR_H