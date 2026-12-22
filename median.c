#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

enum { MAX_GRADE = 100 };

// A grade must occupy the entire line.
static int parse_grade(const char *line, size_t length)
{
    if (length == 0) {
        return -1;
    }

    int grade = 0;
    for (size_t i = 0; i < length; ++i) {
        if (line[i] < '0' || line[i] > '9') {
            return -1;
        }
        grade = grade * 10 + (line[i] - '0');
        if (grade > MAX_GRADE) {
            return -1;
        }
    }
    return grade;
}

static int print_median(FILE *input)
{
    size_t counts[MAX_GRADE + 1] = {0};
    size_t total = 0;
    char *line = NULL;
    size_t capacity = 0;
    ssize_t length;

    while ((length = getline(&line, &capacity, input)) != -1) {
        if (length > 0 && line[length - 1] == '\n') {
            --length;
            if (length > 0 && line[length - 1] == '\r') {
                --length;
            }
        }

        int grade = parse_grade(line, (size_t)length);
        if (grade < 0) {
            fprintf(stderr, "Error at line %zu: invalid input ", total + 1);
            fwrite(line, 1, (size_t)length, stderr);
            fputc('\n', stderr);
            free(line);
            return 1;
        }
        ++counts[grade];
        ++total;
    }
    free(line);
    if (ferror(input) || !feof(input) || total == 0) {
        return 1;
    }

    // The lower median has index (total - 1) / 2 in the sorted grades.
    size_t index = (total - 1) / 2;
    for (int grade = 0; grade <= MAX_GRADE; ++grade) {
        if (index < counts[grade]) {
            return printf("%d\n", grade) < 0;
        }
        index -= counts[grade];
    }
    return 1;
}

int main(int argc, char *argv[])
{
    FILE *input = stdin;
    if (argc > 1 && !(argv[1][0] == '-' && argv[1][1] == '\0')) {
        input = fopen(argv[1], "r");
        if (input == NULL) {
            return 1;
        }
    }

    int status = print_median(input);
    if (input != stdin && fclose(input) != 0) {
        return 1;
    }
    return status;
}
