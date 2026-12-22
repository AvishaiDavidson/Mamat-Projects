#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

static int matchhere(const char *text, const char *regexp);

static int matchstar(const char *text, char c, const char *rest)
{
    // Try the rest of the pattern first, allowing zero repetitions.
    while (!matchhere(text, rest)) {
        if (*text == '\0' || (c != '.' && c != *text)) {
            return 0;
        }
        ++text;
    }
    return 1;
}

static int matchhere(const char *text, const char *regexp)
{
    while (*regexp != '\0') {
        if (regexp[1] == '*') {
            return matchstar(text, regexp[0], regexp + 2);
        }
        if (regexp[0] == '$' && regexp[1] == '\0') {
            return *text == '\0';
        }
        if (*text == '\0' || (*regexp != '.' && *regexp != *text)) {
            return 0;
        }
        ++text;
        ++regexp;
    }
    return 1;
}

static int match(const char *text, const char *regexp)
{
    if (*regexp == '^') {
        return matchhere(text, regexp + 1);
    }

    // The end of the line is also a possible starting position.
    do {
        if (matchhere(text, regexp)) {
            return 1;
        }
    } while (*text++ != '\0');
    return 0;
}

int main(int argc, char *argv[])
{
    if (argc != 3) {
        return 1;
    }

    FILE *input = stdin;
    if (!(argv[1][0] == '-' && argv[1][1] == '\0')) {
        input = fopen(argv[1], "r");
        if (input == NULL) {
            return 1;
        }
    }

    char *line = NULL;
    size_t capacity = 0;
    ssize_t length;
    int status = 0;
    while ((length = getline(&line, &capacity, input)) != -1) {
        if (length > 0 && line[length - 1] == '\n') {
            line[length - 1] = '\0';
        }
        if (match(line, argv[2]) && puts(line) == EOF) {
            status = 1;
            break;
        }
    }
    free(line);

    if (ferror(input) || !feof(input) || fflush(stdout) == EOF) {
        status = 1;
    }
    if (input != stdin && fclose(input) != 0) {
        status = 1;
    }
    return status;
}
