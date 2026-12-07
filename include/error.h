#ifndef ERROR_H
#define ERROR_H

#include <stddef.h>

#include "source_location.h"


typedef enum ErrorCode
{
    ERR_OK = 0,

    ERR_FILE_CLOSE,
    ERR_FILE_OPEN
} ErrorCode;

typedef struct Error
{
    ErrorCode code;
    SourceLocation source;
} Error;


#define IGNORE_COLUMN 0
#define IGNORE_LINE   0

#define ERROR_OK                                                   \
    ( (Error) {                                                    \
        .code   = ERR_OK,                                          \
        .source = { .line = IGNORE_LINE, .column = IGNORE_COLUMN } \
    } )


static inline Error error_make(
    const ErrorCode code,
    const size_t line,
    const size_t column)
{
    return (Error) {
        .code   = code,
        .source = { .line = line, .column = column }
    };
}


const char* error_string(const ErrorCode error);

#endif
