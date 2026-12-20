/*
 * AI-generated test implementation.
 * This code was generated solely to test the automated
 * testing system of the course.
 * It is not my original solution and is not intended
 * to be submitted as my homework solution.
 */

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>

int main(int argc, char *argv[])
{
    FILE *file = stdin;

    /* Open the input file if necessary */
    if (argc == 2 && strcmp(argv[1], "-") != 0) {
        file = fopen(argv[1], "r");

        if (file == NULL) {
            return 1;
        }
    }

    size_t histogram[101] = {0};
    size_t num_of_grades = 0;
    size_t line_number = 0;

    char *line = NULL;
    size_t capacity = 0;
    ssize_t length;

    /* Read and validate each line */
    while ((length = getline(&line, &capacity, file)) != -1) {

        line_number++;

        /* Remove the newline character */
        if (length > 0 && line[length - 1] == '\n') {
            line[--length] = '\0';
        }

        /* Convert the input to an integer */
        char *end;
        errno = 0;

        long grade = strtol(line, &end, 10);

        /* Validate the input */
        if (errno == ERANGE ||
            end == line ||
            end != line + length ||
            grade < 0 ||
            grade > 100) {

            fprintf(stderr,
                    "Error at line %zu: invalid input %s\n",
                    line_number, line);

            free(line);

            if (file != stdin) {
                fclose(file);
            }

            return 1;
        }

        histogram[grade]++;
        num_of_grades++;
    }

    free(line);

    int read_error = ferror(file);

    if (file != stdin) {
        fclose(file);
    }

    if (read_error || num_of_grades == 0) {
        return 1;
    }

    /* Calculate the lower median position */
    size_t median_position =
        num_of_grades / 2 + num_of_grades % 2;

    size_t cumulative = 0;

    /* Find the median using the histogram */
    for (int grade = 0; grade <= 100; grade++) {

        cumulative += histogram[grade];

        if (cumulative >= median_position) {
            printf("%d\n", grade);
            return 0;
        }
    }

    return 1;
}