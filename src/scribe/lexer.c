#include <ctype.h>   // isprint
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "error.h"
#include "lexer.h"
#include "token.h"


#define BYTE_LEN 1
#define OFFSET_ZERO 0


static Error get_file_as_bytes(const char* const file, uint8_t** const file_bytes, size_t* const file_size) {
	size_t bytes = 0;
	uint8_t* data = NULL;
	Error error = ERROR_OK;
	long size = 0;

	FILE* handle = fopen(file,"rb");
	if (!handle) {
		error = error_make(ERR_FILE_OPEN, IGNORE_LINE, IGNORE_COLUMN);
		goto finally;
	}

	if (fseek(handle, 0, SEEK_END) != 0) {
		error = error_make(ERR_FILE_SEEK, IGNORE_LINE, IGNORE_COLUMN);
		goto finally;
	}

	size = ftell(handle);
	if (size < 0) {
		error = error_make(ERR_FILE_TELL, IGNORE_LINE, IGNORE_COLUMN);
		goto finally;
	}
	else if (size == 0) {
		error = error_make(ERR_FILE_EMPTY, IGNORE_LINE, IGNORE_COLUMN);
		goto finally;
	}

	if (fseek(handle, OFFSET_ZERO, SEEK_SET) != 0) {
		error = error_make(ERR_FILE_SEEK, IGNORE_LINE, IGNORE_COLUMN);
		goto finally;
	}

	data = malloc((size_t)size);
	if (!data) {
		error = error_make(ERR_MEM_ALLOCATE, IGNORE_LINE, IGNORE_COLUMN);
		goto finally;
	}

	bytes = fread(data, BYTE_LEN, (size_t)size, handle);
	if (bytes != (size_t)size) {
		if (ferror(handle)) {
			error = error_make(ERR_FILE_READ, IGNORE_LINE, IGNORE_COLUMN);
		} else {
			error = error_make(ERR_FILE_UNEXPECTED_EOF, IGNORE_LINE, IGNORE_COLUMN);
		}
		free(data);
		goto finally;
	}

	finally:
	if (handle && fclose(handle) != 0 && error.code == ERR_OK)
		error = error_make(ERR_FILE_CLOSE, IGNORE_LINE, IGNORE_COLUMN);

	if (error.code == ERR_OK) {
		*file_bytes = data;
		*file_size = (size_t)size;
	}
	else {
		*file_bytes = NULL;
		*file_size = 0;
	}

	return error;
}

Error lex(const char* const file) {
	uint8_t* file_bytes = NULL;
	size_t file_size = 0;

	Error error = get_file_as_bytes(file, &file_bytes, &file_size);

	if (error.code == ERR_OK && file_size > 0) {
		Token* file_tokens = NULL;

		error = get_tokens(file_bytes, &file_tokens);
	}

	return error;
}