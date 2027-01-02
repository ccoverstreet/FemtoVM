#include <stdio.h>

#include "./stack.h"
#include "./vm.h"

#define PROG_SIZE 32

uint32_t PROG[PROG_SIZE] = {
	0x00000001, // Push 3 onto stack and store as loop limit in 1
	0x00000001,
	0x00000001, 
	0x00000003,
	0x00000004,
	0x00000001,
	0x00000001,
	0x00000003,
	0x00000006, // Load i from ram and jmp if zero
	0x00000016, // jmp delta
	0x00000001, // Preload address for storage of x
	0x00000000,
	0x00000001,	// x = x + 3
	0x00000000,
	0x00000003, // Load x from ram
	0x00000001, // Push 3 to add to x on stack
	0x00000003,
	0x00000007, // Add x + 3
	0x00000004, // Store back in x
	0x00000001, // Preload address for i
	0x00000001,
	0x00000001, // Load I and sub
	0x00000001,
	0x00000003,
	0x00000001, // Push 1
	0x00000001,
	0x00000008, // Sub
	0x00000004, // Store back into i
	0x00000005,
	0xffffffe9,


};

int main() {
	FemtoVM vm = FemtoVM_new(8, 8);
	FemtoVM_load_program(&vm, PROG, PROG_SIZE);

	int ret = FemtoVM_run_program(&vm);
	if (ret) {
		fprintf(stderr,
				"Error: problem in FemtoVM_run_program: %d\n", ret);
		return 1;
	};



	if (FemtoVM_delete(&vm)) {
		fprintf(stderr,
				"Error: unable to free in FemtoVM_delete\n");
		return 1;
	}

	return 0;
}
