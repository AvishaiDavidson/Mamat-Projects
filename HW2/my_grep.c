#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int match(char *text, char *regex);
int matchhere(char *text, char *regex);
int matchstar(char *text, char c, char *regex);

int main(int argc, char *argv[]) {
    FILE *file = stdin;

    // Use stdin by default, or open the given file
    if (argc >= 2 && strcmp(argv[1], "-") != 0) {
        file = fopen(argv[1], "r");
        if (file == NULL) {
            return 1;
        }
    }

    char *buf = NULL;
    size_t size = 0; // for the func getlinre to alloc memory
    ssize_t len = 0;

    while((len = getline(&buf, &size, file)) != -1) {

        if(buf[len - 1] == '\n') { //for case when EOF comes after line
            buf[--len] = '\0';
        }
        if(match(buf, argv[2]) == 1) {
            fprintf(stdout,"%s\n",buf);
        }

    }

    if (!feof(file) || ferror(file)) { // if error acure at the open 
                                        //or read from file
        free(buf);

        if (file != stdin) {
           fclose(file);
        }

        return 1;
    }

    free(buf);

    if (file != stdin) {
        fclose(file);
    }

    return 0;
}


int match(char *text, char *regex)
{
    if (regex[0] == '^') {
        return matchhere(text, regex + 1);
    }

    do {
        if (matchhere(text, regex)) {
            return 1;
        }
    } while (*text++ != '\0');

    return 0;
}


int matchhere(char *text, char *regex)
{
    if (regex[0] == '\0') {
        return 1;
    }

    if (regex[1] == '*') {
        return matchstar(text, regex[0], regex + 2);
    }

    if (regex[0] == '$' && regex[1] == '\0') {
        return text[0] == '\0';
    }

    if (text[0] != '\0' &&
        (regex[0] == '.' || regex[0] == text[0])) {
        return matchhere(text + 1, regex + 1);
    }

    return 0;
}


int matchstar(char *text, char c, char *regex)
{
    do {
        if (matchhere(text, regex)) {
            return 1;
        }
    } while (*text != '\0' && (*text++ == c || c == '.'));

    return 0;
}