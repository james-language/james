#include "error.h"


const char* error_string(const ErrorCode error)
{
    switch (error)
    {
    case ERR_OK:
        return "Success";

    case ERR_FILE_CLOSE:
        return "Cannot close the file";

    case ERR_FILE_EMPTY:
        return "The file is empty";

    case ERR_FILE_OPEN:
        return "Cannot open the file";

    case ERR_FILE_READ:
        return "Cannot read the file";

    case ERR_FILE_SEEK:
        return "Cannot seek on the file";

    case ERR_FILE_TELL:
        return "Cannot tell on the file";

    case ERR_FILE_UNEXPECTED_EOF:
        return "An unexpected end-of-file obtained on the file";

    case ERR_MEM_ALLOCATE:
        return "Cannot allocate memory";

    default:
        return "Unknown error";
    }
}
