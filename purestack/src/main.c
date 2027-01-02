#include <stdio.h>

#include "./stack.h"
#include "./vm.h"

#define PROG_SIZE 32

uint32_t PROG[PROG_SIZE] = {
	0x00000000,
	0x00000001,
	0x00000003,
	0x00000001,
	0x00000fff,
	0x00000004,
	0x00000001,
	0x00000003,
	0x00000003,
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
