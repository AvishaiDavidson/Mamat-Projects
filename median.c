#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int err(int line , FILE *file, char *message);
void print_median(int *histogram, int num_of_grades);

int main(int argc, char *argv[])
{

    char *path;
    size_t fsize =100;
    if (argc >= 2 && argv[1] != "-") {
        path = argv[1];
    } else {     
        getline(&path, &fsize, stdin);
        path[strlen(path) - 1] = '\0'; // remove the newline character
    }

    FILE *file = fopen(path, "r");

    int num_of_grades = 0;
    int histogram[101] = {0}; // Initialize histogram array to 0
    char c;
    int digits = 0;
    int grade = 0;
    char *messege = malloc(5*sizeof(char)); // Allocate memory for the message

    if(messege == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        free(messege);
        fclose(file);
        return 1;
    }

    messege[0] = '\0'; // Initialize the message string

    while((c = fgetc(file)) != EOF) {
        if(c == '\n') {
            if(digits == 0) {
                return err(num_of_grades + 1, file, "empty line");
            }
            messege[0] = '\0';
            histogram[grade]++;
            num_of_grades++;
            grade = 0;
            digits = 0;
            continue;;
        }
    
        if (c >= '0' && c <= '9') {
            grade = grade * 10 + (c - '0');
            digits++;
            if (grade <= 100) {
                messege[digits-1] = c;
                messege[digits] = '\0';
                continue;
            }
        }
        messege[digits] = c;
        messege[digits + 1] = '\0';
        return err(num_of_grades + 1, file, messege);
    }

    if (digits > 0) {
        histogram[grade]++;
        num_of_grades++;
    }

    print_median(histogram, num_of_grades);
    free(messege);
    fclose(file);
    return 0;
}

int err(int line, FILE *file, char *message) {
    int c;

    fprintf(stderr, "Error at line %d: invalid input %s", line, message);

    while ((c = fgetc(file)) != EOF && c != '\n') {
        fputc(c, stderr);
    }
    free(message);
    fclose(file);
    return 1;
}

void print_median(int *histogram, int num_of_grades) {
    int count = 0;
    int med_grade = 0;
    for (int i = 100; i >= 0; i--) {
        count += histogram[i];
        if (count > (num_of_grades / 2)) {
            med_grade = i;
        }

    }
    fprintf(stdout,"%d", med_grade);
}