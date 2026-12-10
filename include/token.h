#ifndef TOKEN_H
#define TOKEN_H

#include <stdint.h>

#include "error.h"


typedef enum TokenType
{
	TOK_EOF = 0
} TokenType;


typedef struct Token {
	TokenType type;
} Token;


Error get_tokens(const uint8_t* const file_bytes, Token** const file_tokens);

#endif
