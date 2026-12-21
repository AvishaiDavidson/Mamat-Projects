#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int err(FILE *file, int line, char *message);
void mid_print(int *histogram, int num_of_grades);

int main(int argc, char *argv[]) {

    FILE *file = stdin;

    // Use stdin by default, or open the given file
    if (argc >= 2 && strcmp(argv[1], "-") != 0) {
        file = fopen(argv[1], "r");
        if (file == NULL) {
            return 1;
        }
    }

    // Count how many times each grade appears
    int histogram[101] = {0};
    int num_of_grades = 0;
    int digits = 0;
    int c = 0;
    char message[6] = {0};
    int grade = 0;
    int line = 1;

    // Read the file one character at a time
    while(c != EOF) {
        c = fgetc(file);

        if(c == EOF) {
            break;
        }

        // Save the input in case of an error
        message[digits] = c;
        message[digits+1] = '\0';

        if(c == '\n') {
            line++;

            // Empty lines are not allowed
            if(digits == 0) {
                ungetc(c, file);
                return err(file, line-1, "");
            }

            // Add the grade to the histogram
            histogram[grade]++;
            num_of_grades++;

            // Reset the variables for the next line
            digits = 0;
            message[0] = '\0';
            grade = 0;
            continue;
        }

        if(c >= '0' && c <= '9') {

            // Convert the digits into a number
            grade = grade * 10 + (c - '0');
            digits++;

            // Check the number of digits and the grade range
            if(digits > 4 || grade > 100) {
                return err(file, line, message);
            }
        } else {
            digits++;
            return err(file, line, message); // Invalid character
        }
    }

    // Handle the last grade if the file ends without a newline
    if (digits > 0) {
        histogram[grade]++;
        num_of_grades++;
    }

    mid_print(histogram, num_of_grades);
    fclose(file);
    return 0;
}

// Print the invalid line to stderr and close the file
int err(FILE *file, int line, char *message) {
    fprintf(stderr, "Error at line %d: invalid input %s",
            line, message);

    // Read and print the rest of the invalid line
    int c = 0;
    while((c = fgetc(file)) != EOF && c != '\n') {
        fprintf(stderr, "%c", c);
    }

    fprintf(stderr, "\n");

    if (file != NULL) {
        fclose(file);
    }

    return 1;
}

// Find the lower median using the histogram
void mid_print(int *histogram, int num_of_grades) {
    int count = 0;

    // Count the grades from lowest to highest
    for (int i = 0; i < 101; i++) {
        count += histogram[i];

        // Stop when reaching the middle grade
        if (count >= (num_of_grades / 2 + num_of_grades % 2)) {
            printf("%d\n", i);
            break;
        }
    }
}