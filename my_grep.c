#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int get_line(char **buf, FILE *file);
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
    int len;

    // Read each line and print it if it matches the regex
    while ((len = get_line(&buf, file)) != -1) {
        if(match(buf, argv[2]) == 1) {
            fprintf(stdout,"%s\n",buf);
        }
    }

    free(buf);

    // Check if the reading stopped because of an error
    if (!feof(file) || ferror(file)) {
        //free(buf);

        if (file != stdin) {
           fclose(file);
        }

        return 1;
    }

    //free(buf);

    // Close the file only if it is not stdin
    if (file != stdin) {
        fclose(file);
    }

    return 0;
}


// Read a full line without a fixed length limit
int get_line(char **buf, FILE *file)
{
    size_t len = 0;
    size_t size = 0;

    while (1) {
        // Increase the buffer size by 100 bytes each time
        size += 100;

        char *temp = realloc(*buf, size);

        // Keep the original pointer if realloc fails
        if (temp == NULL) {
            return -1;
        }

        *buf = temp;

        // Continue reading from where the previous read stopped
        if (fgets(*buf + len, 100, file) == NULL) {
            if (ferror(file) || len == 0) {
                return -1;
            }

            // Handle the last line if it has no newline
            return (int)len;
        }

        // Add the number of new characters to the total length
        len += strlen(*buf + len);

        // Remove the newline and return the length of the line
        if (len > 0 && (*buf)[len - 1] == '\n') {
            (*buf)[len - 1] = '\0';
            return (int)(len - 1);
        }
    }
}


// Check if the regex matches anywhere in the text
int match(char *text, char *regex)
{
    // If the regex starts with ^, match only from the beginning
    if (regex[0] == '^') {
        return matchhere(text, regex + 1);
    }

    // Try to match the regex from every position in the text
    do {
        if (matchhere(text, regex)) {
            return 1;
        }
    } while (*text++ != '\0');

    return 0;
}


// Check if the regex matches from the current position
int matchhere(char *text, char *regex)
{
    // If we reached the end of the regex, we found a match
    if (regex[0] == '\0') {
        return 1;
    }

    // Handle zero or more appearances of the current character
    if (regex[1] == '*') {
        return matchstar(text, regex[0], regex + 2);
    }

    // If the regex ends with $, the text must also end here
    if (regex[0] == '$' && regex[1] == '\0') {
        return text[0] == '\0';
    }

    // Check the current character and continue to the next one
    if (text[0] != '\0' &&
        (regex[0] == '.' || regex[0] == text[0])) {
        return matchhere(text + 1, regex + 1);
    }

    return 0;
}


// Handle the * operator in the regex
int matchstar(char *text, char c, char *regex)
{
    // Try matching the rest of the regex with zero or more repetitions
    do {
        if (matchhere(text, regex)) {
            return 1;
        }
    } while (*text != '\0' && (*text++ == c || c == '.'));

    return 0;
}