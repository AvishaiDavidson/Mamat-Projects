#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int err(FILE *file, int line, char *message);
void mid_print(int *histogram, int num_of_grades);

int main(int argc, char *argv[]) {

    FILE *file = stdin;

    if (argc >= 2 && strcmp(argv[1], "-") != 0) {
        file = fopen(argv[1], "r");
        if (file == NULL) {
            return 1;
        }
    }

    int histogram[101] = {0}; 
    int num_of_grades = 0;
    int digits = 0;
    int c = 0;
    char message[6] = {0};
    int grade = 0;
    int line = 1;

    while(c != EOF) {
        c = fgetc(file);

        if(c == EOF) {
            break;
        }

        message[digits] = c;
        message[digits+1] = '\0';

        if(c == '\n') {
            line++;
            if(digits == 0) {
                ungetc(c, file);
                return err(file, line-1, ""); //empty line
            }
            histogram[grade]++;
            num_of_grades++;
            digits = 0;
            message[0] = '\0';
            grade = 0;  
            continue;         
        }

        if(c >= '0' && c <= '9') {
            grade = grade * 10 + (c - '0');
            digits++;
            if(digits > 4 || grade > 100) {
                return err(file, line, message); //invalid grade
            }
        } else {
            digits++;
            return err(file, line, message); //invalid character
        }
    }

    if (digits > 0) {
        histogram[grade]++;
        num_of_grades++;
    }

    mid_print(histogram, num_of_grades);
    fclose(file);
    return 0;
}

int err(FILE *file, int line, char *message) {
    fprintf(stderr, "Error at line %d: invalid input %s", line, message);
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

void mid_print(int *histogram, int num_of_grades) {
    int count = 0;
    for (int i = 0; i < 101; i++) {
        count += histogram[i];
        if (count >= (num_of_grades / 2 + num_of_grades % 2)) {
            printf("%d\n", i);
            break;
        }
    }

}