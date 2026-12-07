#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "error.h"
#include "scribe.h"


static const char* const JAMES_EXTENSION = ".jms";


static Error process_file(const char* const file) {
    return scribe(file);
}


int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: james <file%s>\n", JAMES_EXTENSION);
        return EXIT_FAILURE;
    }

    const char* dot = strrchr(argv[1], '.');
    if (!(dot && strcmp(dot, JAMES_EXTENSION) == 0)) {
        fprintf(stderr, "The file %s does not have the james extension (%s)\n", argv[1], JAMES_EXTENSION);
        return EXIT_FAILURE;
    }

    Error error = process_file(argv[1]);
    fprintf(stderr,
        "%zu:%zu: error: %s (%d)\n",
        error.source.line,
        error.source.column,
        error_string(error.code),
        (int)error.code);

    printf("\n");

    return EXIT_SUCCESS;
}
