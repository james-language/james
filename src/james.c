#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char* const JAMES_EXTENSION = ".jms";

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

    printf("File: %s\n", argv[1]);

    printf("\n");

    return EXIT_SUCCESS;
}
