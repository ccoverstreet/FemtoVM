#include "./stack.h"

#include <stdlib.h>

Stack Stack_new(size_t size) {
	Stack s = {};
	s.stack = (unsigned int*)calloc(size, sizeof(unsigned int));
	s.size = size;
	s.cur_ind = -1;
	return s;
}

bool Stack_push(Stack *s, unsigned int val) {
	// Check if still room
	if (s->cur_ind == s->size - 1) return true;

	s->cur_ind++;
	s->stack[s->cur_ind] = val;

	return false;
}

unsigned int Stack_pop(Stack *s) {
	// Check if still room
	if (s->cur_ind == -1) return -1;

	unsigned int val = s->stack[s->cur_ind];
	s->stack[s->cur_ind] = 0;

	s->cur_ind--;

	return val;
}
