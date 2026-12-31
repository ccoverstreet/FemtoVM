#pragma once

#include <stddef.h>

typedef struct Stack Stack;

struct Stack {
	unsigned int *stack;
	size_t size;
	int cur_ind;
};

Stack Stack_new(size_t size);
bool Stack_push(Stack *s, unsigned int val);
unsigned int Stack_pop(Stack *s);
