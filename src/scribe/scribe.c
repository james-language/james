#include "error.h"
#include "lexer.h"
#include "scribe.h"
#include "source_location.h"


Error scribe(const char* const file) {

	return lex(file);
}