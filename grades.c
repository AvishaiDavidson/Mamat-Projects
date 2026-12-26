#include "grades.h"
#include "linked-list.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct course {
    char *name;
    int grade;
}Course;

// Two students can take the same course and have different grades.
typedef struct student {
    char *name;
    int id;
    // Keep the average here so calc-avg can skip the walk through the courses.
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

    // These callbacks are for students. The course callbacks go in student_create.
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

    // student_destroy takes care of the courses too.
    list_destroy(grades->students);
    free(grades);
    return;
}


int grades_add_student(struct grades *grades, const char *name, int id){
    if (grades == NULL || name == NULL) {
        return 1;
    }

    // Names can repeat, IDs can't.
    if (find_student(grades, id) != NULL) {
        return 1;
    }

    Student *temp_student = student_create(name, id);
    if (temp_student == NULL) {
        return 1;
    }

    // print-all needs the students in the order they were added.
    int result = list_push_back(grades->students, temp_student);
    student_destroy(temp_student); // We still own the temporary student, even if the insert failed.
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

    // Only check this student's courses for duplicates.
    if (course_exist(student->courses, name) != 0) {
        return 1;
    }

    Course *course = course_create(name, grade);
    if (course == NULL) {
        return 1;
    }

    int result = list_push_back(student->courses, course);
    course_destroy(course); // The list made its own copy on success.
    
    // A failed insert should leave both the count and the average unchanged.
    if (result != 0) {
        return 1;
    }

    // Use the old count here since the average still covers the previous courses.
    float total = student->avrage * student->num_courses + grade;
    student->num_courses++;
    student->avrage = total / student->num_courses;
    
    return result;
}


float grades_calc_avg(struct grades *grades, int id, char **out){
    // Check out first since the error cases below write to *out.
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

    // The caller will free *out, so we can't just pass back student->name.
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

    // We already have the student here. Calling grades_print_student would search again.
    struct iterator *it = list_begin(grades->students);
    while (it != NULL) {
        Student *student = (Student *)list_get(it);
        print_student_efficient(student);
        it = list_next(it);
    }
    return 0;
}


char* create_string(const char *str) {
    // strlen skips the  '\0' at the end.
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
    // A student with no courses has an average of 0.
    student->avrage = 0;
    student->num_courses = 0;
    student->courses = list_init(course_clone, course_destroy);
    if (student->courses == NULL) {
        // The name was already allocated before list_init failed.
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

    // The caller might reuse this buffer for the next coutse name.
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

    // The new list starts empty. push_back calls course_clone for each course.
    struct iterator *it = list_begin(student->courses);

    while (it != NULL) {
        Course *course = list_get(it);

        if (list_push_back(copy->courses, course) != 0) {
            // This also frees the courses we managed to copy so far.
            student_destroy(copy);
            return 1;
        }

        it = list_next(it);
    }

    // Only hand back the student once all the courses are copied.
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
    // course_create copies the name as well, so the original can be freed safely.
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

// Returns the actual student in the list, so changes made through this pointer stick.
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
            return 1; // Same name, even if the strings have different addresses.
        }
        it = list_next(it);
    }
    return 0; // No match
}

void print_student_efficient(Student *student) {
    if (student == NULL) {
        return;
    }

    // With no courses the line ends right after the colon.
    printf("%s %d:", student->name, student->id);

    struct iterator *it = list_begin(student->courses);
    while (it != NULL) {
        Course *course = (Course *)list_get(it);
        printf(" %s %d", course->name, course->grade);
        // Look ahead so we don't leave a comma after the last course.
        it = list_next(it);
        if (it != NULL) {
            printf(",");
        }
    }
    printf("\n");
}
