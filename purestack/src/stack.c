#include "./stack.h"

#include <stdlib.h>

Stack Stack_new(size_t size) {
	Stack s = {};
	s.stack = (uint32_t*)calloc(size, sizeof(uint32_t));
	s.size = size;
	s.cur_ind = -1;
	return s;
}

int Stack_delete(Stack *s) {
	free(s->stack);
	return 0;
}

int Stack_push(Stack *s, uint32_t val) {
	// Check if still room
	if (s->cur_ind == s->size - 1) return true;

	s->cur_ind++;
	s->stack[s->cur_ind] = val;

	return false;
}

int Stack_pop(Stack *s, uint32_t *dest) {
	// Check if still room
	if (s->cur_ind == -1) return 1;

	uint32_t val = s->stack[s->cur_ind];
	s->stack[s->cur_ind] = 0;

	s->cur_ind--;

	*dest = val;

	return 0;
}
