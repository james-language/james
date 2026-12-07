#include <stdio.h>

#include "error.h"
#include "lexer.h"


static Error get_file_as_bytes(const char* const file) {
	Error error = ERROR_OK;

	FILE* handle = fopen(file,"rb");
	if (!handle) {
		error = error_make(ERR_FILE_OPEN, IGNORE_LINE, IGNORE_COLUMN);
		goto finally;
	}

	finally:
	if (handle && fclose(handle) != 0)
		error = error_make(ERR_FILE_CLOSE, IGNORE_LINE, IGNORE_COLUMN);

	return error;
}

Error lex(const char* const file) {
	Error error = get_file_as_bytes(file);

	printf("File: %s\n", file);

	return error;
}