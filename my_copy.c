#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {

    FILE *input = stdin;
    FILE *output = stdout;

    if (strcmp(argv[1], "-") != 0) {
        input = fopen(argv[1], "rb");
        if (input == NULL) {
            fprintf(stderr, "Error occurred\n");
            return 1;
        }
    }

    if (strcmp(argv[2], "-") != 0) {
        output = fopen(argv[2], "wb");
        if (output == NULL) {
            fprintf(stderr, "Error occurred\n");
            return 1;
        }
    }
    size_t n;
    char buffer[1024*64];
    while((n=fread(buffer,1,sizeof(buffer),input)) > 0) {
        if (fwrite(buffer, 1, n, output) != n) {
            fprintf(stderr, "Error occurred\n");
            return 1;
        }
    }

    if (ferror(input)) {
        fprintf(stderr, "Error occurred\n");
        return 1;
    }
    if (input != stdin) {
        fclose(input);
    }

    if (output != stdout) {
        if (fclose(output) != 0) {
            fprintf(stderr, "Error occurred\n");
            return 1;
        }
    } else if (fflush(stdout) != 0) {
        fprintf(stderr, "Error occurred\n");
        return 1;
    }

    return 0;
}