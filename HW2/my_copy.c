#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {

    FILE *input = stdin;
    FILE *output = stdout;

    // Use stdin by default, or open the given input file
    if (strcmp(argv[1], "-") != 0) {
        input = fopen(argv[1], "rb");
        if (input == NULL) {
            fprintf(stderr, "Error occurred\n");
            return 1;
        }
    }

    // Use stdout by default, or open the given output file
    if (strcmp(argv[2], "-") != 0) {
        output = fopen(argv[2], "wb");
        if (output == NULL) {
            fprintf(stderr, "Error occurred\n");
            return 1;
        }
    }

    // Use a 64KB buffer to copy the file in blocks
    size_t n;
    char buffer[1024*64];

    while((n=fread(buffer,1,sizeof(buffer),input)) > 0) {

        // Write only the bytes that were actually read
        if (fwrite(buffer, 1, n, output) != n) {
            fprintf(stderr, "Error occurred\n");
            return 1;
        }
    }

    // Check if the reading stopped because of an error
    if (ferror(input)) {
        fprintf(stderr, "Error occurred\n");
        return 1;
    }

    // Close the input file if it is not stdin
    if (input != stdin) {
        fclose(input);
    }

    // Close the output file and check for writing errors
    if (output != stdout) {
        if (fclose(output) != 0) {
            fprintf(stderr, "Error occurred\n");
            return 1;
        }

    // Flush stdout without closing it
    } else if (fflush(stdout) != 0) {
        fprintf(stderr, "Error occurred\n");
        return 1;
    }

    return 0;
}