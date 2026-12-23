#include <stdio.h>
#include <stdlib.h>
#include "common.h"
#include "stack.h"

typedef enum result Result;

// The top element is at index num_of_elements - 1
struct stack
{
    elem_t *stack_bottom;
    size_t num_of_elements;
    size_t max_size;
    clone_t clone;
    destroy_t destroy;
    print_t print;
};

Stack stack_create(size_t max_size,
                   clone_t clone,
                   destroy_t destroy,
                   print_t print) {
    
    if(max_size == 0 || clone == NULL || destroy == NULL || print == NULL) {
        return NULL; 
    }
    Stack new_stack = malloc(sizeof(struct stack));
    if(new_stack == NULL) {
        return NULL;
    }

    // Allocate space for all the pointers at once
    new_stack -> max_size = max_size;
    new_stack -> stack_bottom = malloc(max_size * sizeof(elem_t));
    if(new_stack -> stack_bottom == NULL) {
        free(new_stack);
        return NULL;
    }
    new_stack -> num_of_elements = 0;
    new_stack -> clone = clone;
    new_stack -> destroy = destroy;
    new_stack -> print = print;
    return new_stack;
}

Result stack_destroy(Stack s) 
{
    if(s == NULL) {
        return FAIL;
    }

    // Free only the elements still in the stack
    for(size_t i = 0 ; i < s -> num_of_elements ; i++) {
        s -> destroy(s -> stack_bottom[i]);
    }
    free(s -> stack_bottom);
    free(s);
    return SUCCESS;
}

Result stack_push(Stack s, elem_t e)
{
    if(s == NULL || e == NULL) {
        return FAIL;
    }

    if(s -> num_of_elements == s -> max_size) {
        return FAIL;
    }
    elem_t copy = s -> clone(e);
    if(copy == NULL) {
        return FAIL;
    }
    s -> stack_bottom[s -> num_of_elements] = copy;
    s -> num_of_elements++;
    return SUCCESS;
}

void stack_pop(Stack s)
{
    if(s != NULL && s -> num_of_elements != 0) {
        s -> destroy(s -> stack_bottom[s -> num_of_elements -1]);
        s -> num_of_elements--;
    }
}

elem_t stack_peek(Stack s)
{
    if(s != NULL && s -> num_of_elements != 0) {
        return s -> stack_bottom[s -> num_of_elements -1];
    }
    return NULL;
}

size_t stack_size(Stack s)
{
    if(s != NULL) {
        return s -> num_of_elements;
    }
    return 0;
}

bool stack_is_empty(Stack s)
{
    // Check for NULL first since stack_size(NULL) also returns 0
    if(s == NULL){
        return false;
    }
    if(stack_size(s) == 0) {
        return true;
    }
    return false;
}

size_t stack_capacity(Stack s)
{
    if( s == NULL) {
        return 0;
    }

    return (s -> max_size - stack_size(s));
}

void stack_print(Stack s)
{
    if(s == NULL || stack_is_empty(s)) {
        return;
    }

    // Print from top to bottom
    for(size_t i = s -> num_of_elements; i > 0 ; i--) {
        s -> print((s -> stack_bottom[i-1]));
    }
}
