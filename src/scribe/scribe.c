#include <stdio.h>

#include "error.h"
#include "scribe.h"
#include "source_location.h"

Error scribe(const char* const file) {

	printf("File: %s\n", file);

	return ERROR_OK;
}