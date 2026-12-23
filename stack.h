#ifndef STACK_H
#define STACK_H

#include "common.h"

// Functions the stack uses to handle each element
typedef elem_t (*clone_t)(elem_t e);
typedef void (*destroy_t)(elem_t e);
typedef void (*print_t)(elem_t e);

typedef struct stack* Stack;

Stack stack_create(size_t max_size,
                   clone_t clone,
                   destroy_t destroy,
                   print_t print);

enum result stack_destroy(Stack s);

// Push a copy of the element
enum result stack_push(Stack s, elem_t e);

void stack_pop(Stack s);

// The stack owns the returned element, so don't free it
elem_t stack_peek(Stack s);

size_t stack_size(Stack s);

bool stack_is_empty(Stack s);

// Return the number of free slots
size_t stack_capacity(Stack s);

void stack_print(Stack s);

#endif
