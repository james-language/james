#ifndef ERROR_H
#define ERROR_H

#include <stddef.h>

#include "source_location.h"

typedef enum ErrorCode
{
    ERR_OK = 0
} ErrorCode;

typedef struct Error
{
    ErrorCode code;
    SourceLocation source;
} Error;

#define ERROR_OK ((Error){ ERR_OK, 0, 0 })

const char* error_string(const ErrorCode error);

#endif