#include <stdint.h>
#include <stdio.h>

#include "error.h"
#include "token.h"


Error get_tokens(const uint8_t* const file_bytes, Token** const file_tokens) {
	Error error = ERROR_OK;

	printf("File bytes first: 0x%02X\n", file_bytes[0]);
	printf("File tokens at: %p\n", (void*)file_tokens);

	return error;
}
