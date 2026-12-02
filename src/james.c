#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: james <filename>\n");
        return EXIT_FAILURE;
    }

    printf("File: %s\n", argv[1]);

    printf("\n");

    return EXIT_SUCCESS;
}
