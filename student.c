#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "stack.h"
#include "student.h"

elem_t student_clone(elem_t e)
{
    struct student *s = e; 
    if(s == NULL || s->name == NULL) {
        return NULL;
    }
    struct student *clone_s = malloc(sizeof(struct student));
    if(clone_s == NULL) {
        return NULL;
    }

    // Copy the name since main reuses the same buffer for each line
    clone_s -> name = malloc(strlen(s -> name) + 1);
    if(clone_s -> name == NULL){
        free(clone_s);
        return NULL;
    }
    for(int i = 0; i < strlen(s -> name) ; i++) {
        clone_s -> name[i] = s -> name[i];
    }
    clone_s -> name[strlen(s -> name)] = '\0';
    clone_s -> age = s -> age;
    clone_s -> id = s -> id;
    return clone_s;
}

// Only use this on copies made by student_clone
void student_destroy(elem_t e)
{
    struct student *s = e;
    if(s == NULL){
        return;
    }
    free(s -> name);
    free(s);
}

void student_print(elem_t e)
{
    struct student *s = e;
    if(s == NULL || s -> name ==NULL){
        return;
    }
    printf("student name: %s, age: %d, id: %d.\n", s -> name, s -> age, s-> id);
}
