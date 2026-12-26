#include "grades.h"
#include "linked-list.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct course {
    char *name;
    int grade;
}Course;

typedef struct student {
    char *name;
    int id;
    float avrage;
    int num_courses;
    struct list *courses; 
}Student;

struct grades{
    struct list *students;
};

char* create_string(const char *str);
Student* student_create(const char *name, int id);
Course* course_create(const char *name, int grade);
int student_clone(void *src, void **dst);
void student_destroy(void *element);
int course_clone(void *src, void **dst);
void course_destroy(void *element);
Student* find_student(struct grades *grades, int id);
int course_exist(struct list *courses, const char *name);
void print_student_efficient(Student *student);


struct grades* grades_init(){
    struct grades *grades = malloc(sizeof(struct grades));
    if (grades == NULL) {
        return NULL;
    }

    grades->students = list_init(student_clone, student_destroy);
    if (grades->students == NULL) {
        free(grades);
        return NULL;
    }

    return grades;
}


void grades_destroy(struct grades *grades){
    if (grades == NULL) {
        return;
    }

    list_destroy(grades->students);
    free(grades);
    return;
}


int grades_add_student(struct grades *grades, const char *name, int id){
    if (grades == NULL || name == NULL) {
        return 1;
    }

    if (find_student(grades, id) != NULL) {
        return 1;
    }

    Student *temp_student = student_create(name, id);
    if (temp_student == NULL) {
        return 1;
    }

    int result = list_push_back(grades->students, temp_student);
    student_destroy(temp_student); /* Free the temporary student */
    return result;
}


int grades_add_grade(struct grades *grades,const char *name,int id,int grade) {
    if (grades == NULL || name == NULL || grade < 0 || grade > 100) {
        return 1;
    }

    Student *student = find_student(grades, id);
    if (student == NULL) {
        return 1;
    }

    if (course_exist(student->courses, name) != 0) {
        return 1;
    }

    Course *course = course_create(name, grade);
    if (course == NULL) {
        return 1;
    }

    int result = list_push_back(student->courses, course);
    course_destroy(course); /* Free the temporary course */
    
    if (result != 0) {
        return 1;
    }

    float total = student->avrage * student->num_courses + grade;
    student->num_courses++;
    student->avrage = total / student->num_courses;
    
    return result;
}


float grades_calc_avg(struct grades *grades, int id, char **out){
    if (out == NULL) {
        return -1;
    }

    if (grades == NULL) {
        *out = NULL;
        return -1;
    }

    Student *student = find_student(grades, id);
    if (student == NULL) {
        *out = NULL;
        return -1;
    }

    *out = create_string(student->name);
    if (*out == NULL) {
        return -1;
    }

    return student->avrage;
}


int grades_print_student(struct grades *grades, int id){
    if (grades == NULL) {
        return 1;
    }
    Student *student = find_student(grades, id);
    if (student == NULL) {
        return 1;
    }

    print_student_efficient(student);
    return 0;
}


int grades_print_all(struct grades *grades){
    if (grades == NULL) {
        return 1;
    }

    struct iterator *it = list_begin(grades->students);
    while (it != NULL) {
        Student *student = (Student *)list_get(it);
        print_student_efficient(student);
        it = list_next(it);
    }
    return 0;
}


char* create_string(const char *str) {
    char *copy = malloc(strlen(str) + 1);
    if (copy != NULL) {
        strcpy(copy, str);
        return copy;
    }
    return NULL;
}

Student* student_create(const char *name, int id) {
    Student *student = malloc(sizeof(Student));
    if (student == NULL) {
        return NULL;
    }

    student->name = create_string(name);
    if (student->name == NULL) {
        free(student);
        return NULL;
    }

    student->id = id;
    student->avrage = 0;
    student->num_courses = 0;
    student->courses = list_init(course_clone, course_destroy);
    if (student->courses == NULL) {
        free(student->name);
        free(student);
        return NULL;
    }
    return student;
}

Course* course_create(const char *name, int grade) {
    Course *course = malloc(sizeof(Course));
    if (course == NULL) {
        return NULL;
    }

    course->name = create_string(name);
    if (course->name == NULL) {
        free(course);
        return NULL;
    }

    course->grade = grade;
    return course;
}

int student_clone(void *src, void **dst) {
    if (src == NULL || dst == NULL) {
        return 1;
    }

    Student *student = src;
    Student *copy = student_create(student->name, student->id);

    if (copy == NULL) {
        return 1;
    }

    copy->avrage = student->avrage;
    copy->num_courses = student->num_courses;

    struct iterator *it = list_begin(student->courses);

    while (it != NULL) {
        Course *course = list_get(it);

        if (list_push_back(copy->courses, course) != 0) {
            student_destroy(copy);
            return 1;
        }

        it = list_next(it);
    }

    *dst = copy;
    return 0;
}

void student_destroy(void *element) {
    if (element == NULL) {
        return;
    }

    Student *student = element;

    free(student->name);
    list_destroy(student->courses);
    free(student);
}

int course_clone(void *src, void **dst){
    if (src == NULL || dst == NULL) {
        return 1;
    }
    Course *temp_course = (Course *)src;
    *dst = course_create(temp_course->name, temp_course->grade);
    if (*dst == NULL) {
        return 1;
    }
    return 0;
}

void course_destroy(void *element){
    if (element == NULL) {
        return;
    }

    Course *course = (Course *)element;
    free(course->name);
    free(course);
}

Student* find_student(struct grades *grades, int id) {
    if (grades == NULL) {
        return NULL;
    }
    struct iterator *it = list_begin(grades->students);
    while (it != NULL) {
        Student *student = (Student *)list_get(it);
        if (student->id == id) {
            return student;
        }
        it = list_next(it);
    }
    return NULL;
}

int course_exist(struct list *courses, const char *name) {
    if (courses == NULL || name == NULL) {
        return 1;
    }
    struct iterator *it = list_begin(courses);
    while (it != NULL) {
        Course *course = (Course *)list_get(it);
        if (strcmp(course->name, name) == 0) {
            return 1; /* Course exists */
        }
        it = list_next(it);
    }
    return 0; /* Course does not exist */
}

void print_student_efficient(Student *student) {
    if (student == NULL) {
        return;
    }

    printf("%s %d:", student->name, student->id);

    struct iterator *it = list_begin(student->courses);
    while (it != NULL) {
        Course *course = (Course *)list_get(it);
        printf(" %s %d", course->name, course->grade);
        it = list_next(it);
        if (it != NULL) {
            printf(",");
        }
    }
    printf("\n");
}