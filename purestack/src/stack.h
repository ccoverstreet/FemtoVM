#pragma once

#include <stddef.h>
#include <stdint.h>

typedef struct Stack Stack;

struct Stack {
	uint32_t *stack;
	size_t size;
	int64_t cur_ind;
};

Stack Stack_new(size_t size);
int Stack_delete(Stack *s);
int Stack_push(Stack *s, uint32_t val);
int Stack_pop(Stack *s, uint32_t *dest);
