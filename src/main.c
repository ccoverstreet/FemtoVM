#include <stdio.h>
#include <unistd.h>

#include "./vm.h"
#include "./instruction.h"
#include "./stack.h"

bool proc_sleep(VM *vm) {
	printf("SLEEP");
	sleep(2);

	return false;
}

int main() {
	bool (*itable[16])(VM *vm, unsigned int operand) = {
		inst_noop, // 0x00
		inst_ldr,  // 0x01
		inst_mov,  // 0x02
		inst_add,  // 0x03
		inst_sub,  // 0x04
		inst_cmp,  // 0x05
		inst_jmp,  // 0x06
		inst_jmpc, // 0x07
		inst_push, // 0x08
		inst_pop,  // 0x09
		inst_call, // 0x0a
	};

	bool (*procedures[8])(VM *vm) = {
		proc_sleep
	};

	unsigned int test_prog[20] = {
		0x01000001,
		0x02000002,
		0x02000003,
		0x02000004,
		0x02000005,
		0x02000006,
		0x02000007,
		0x03002001,
		0x03002001,
		0x03002001,
		0x04002001,
		0x0500f002,
		0x08000001,
		0x0900000f,
		0x0a000000,
	};


	printf("Test VM\n");
	VM vm = VM_new(16);
	VM_set_registers_size(&vm, 16);
	VM_set_itable(&vm, itable, 16);
	VM_set_procedures(&vm, procedures, 8);
	VM_load_program(&vm, test_prog, 20);
	VM_run_program(&vm);

	return 0;
}
