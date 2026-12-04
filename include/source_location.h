#ifndef SOURCE_LOCATION_H
#define SOURCE_LOCATION_H

#include <stddef.h>

typedef struct SourceLocation
{
    size_t line;
    size_t column;
} SourceLocation;

#endif