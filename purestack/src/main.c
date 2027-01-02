#include <stdio.h>

#include "./stack.h"
#include "./vm.h"

#define PROG_SIZE 32

uint32_t PROG[PROG_SIZE] = {
	0x00000000,
	0x00000001,
	0x00000002,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000001,
	0x00000048,
	0x00000002,
	0x00000001,
	0x00000048,
	0x00000002,
	0x00000001,
	0x00000048,
	0x00000002,
	0x00000001,
	0x00000048,
	0x00000002,
	0x00000001,
	0x00000048,
	0x00000002,
};

int main() {
	FemtoVM vm = FemtoVM_new(16, 16);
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
