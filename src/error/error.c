#include "error.h"

const char* error_string(const ErrorCode error)
{
    switch (error)
    {
    case ERR_OK:
        return "Success";

    default:
        return "Unknown error";
    }
}