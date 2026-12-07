#include "error.h"


const char* error_string(const ErrorCode error)
{
    switch (error)
    {
    case ERR_OK:
        return "Success";

    case ERR_FILE_CLOSE:
        return "Cannot close the file";

    case ERR_FILE_OPEN:
        return "Cannot open the file";

    default:
        return "Unknown error";
    }
}
