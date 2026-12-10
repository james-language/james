#include <ctype.h>   // isprint
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "error.h"
#include "lexer.h"


#define BYTE_LEN 1
#define OFFSET_ZERO 0


static Error get_file_as_bytes(const char* const file) {
	Error error = ERROR_OK;

	FILE* handle = fopen(file,"rb");
	if (!handle) {
		error = error_make(ERR_FILE_OPEN, IGNORE_LINE, IGNORE_COLUMN);
		goto finally;
	}

	if (fseek(handle, 0, SEEK_END) != 0) {
		error = error_make(ERR_FILE_SEEK, IGNORE_LINE, IGNORE_COLUMN);
		goto finally;
	}

	long size = ftell(handle);
	if (size < 0) {
		error = error_make(ERR_FILE_TELL, IGNORE_LINE, IGNORE_COLUMN);
		goto finally;
	}
	else if (size == 0) {
		error = error_make(ERR_FILE_EMPTY, IGNORE_LINE, IGNORE_COLUMN);
		goto finally;
	}
	printf("size: %ld\n", size);

	if (fseek(handle, OFFSET_ZERO, SEEK_SET) != 0) {
		error = error_make(ERR_FILE_SEEK, IGNORE_LINE, IGNORE_COLUMN);
		goto finally;
	}

	uint8_t* data = malloc((size_t)size);
	if (!data) {
		error = error_make(ERR_MEM_ALLOCATE, IGNORE_LINE, IGNORE_COLUMN);
		goto finally;
	}
	printf("data at: %p\n", (void*)data);

	size_t bytes = fread(data, BYTE_LEN, (size_t)size, handle);
	if (bytes != (size_t)size) {
		if (ferror(handle)) {
			error = error_make(ERR_FILE_READ, IGNORE_LINE, IGNORE_COLUMN);
		} else {
			error = error_make(ERR_FILE_UNEXPECTED_EOF, IGNORE_LINE, IGNORE_COLUMN);
		}
		free(data);
		goto finally;
	}
	printf("bytes read: %zu\n", bytes);
	printf("first: 0x%02X '%c', last: 0x%02X '%c'\n",
		data[0],
		isprint(data[0]) ? data[0] : '.',
		data[bytes - 1],
		isprint(data[bytes - 1]) ? data[bytes - 1] : '.'
	);

	finally:
	if (handle && fclose(handle) != 0 && error.code == ERR_OK)
		error = error_make(ERR_FILE_CLOSE, IGNORE_LINE, IGNORE_COLUMN);

	return error;
}

Error lex(const char* const file) {
	Error error = get_file_as_bytes(file);

	printf("File: %s\n", file);

	return error;
}