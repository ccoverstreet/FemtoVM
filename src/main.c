#include <stdio.h>

#include "./vm.h"
#include "./instruction.h"

int main() {
	bool (*itable[16])(VM *vm, unsigned int operand) = {
		inst_noop,
		inst_ldr,
		inst_mov,
		inst_add,
		inst_sub,
	};

	unsigned int test_prog[16] = {
		0x01000001,
		0x02000002,
		0x02000003,
		0x02000004,
		0x02000005,
		0x02000006,
		0x02000007,
		0x02000008,
		0x02000009,
		0x0200000a,
		0x0200000e,
		0x03002000,
		0x03002000,
		0x03002000,
		0x04002000,
	};


	printf("Test VM\n");
	VM vm = VM_new(16);
	VM_set_registers_size(&vm, 16);
	VM_set_itable(&vm, itable, 16);
	VM_load_program(&vm, test_prog, 16);
	VM_run_program(&vm);


	return 0;
}
