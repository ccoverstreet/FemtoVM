#include <stdio.h>
#include <unistd.h>

#include "./vm.h"
#include "./instruction.h"
#include "./stack.h"

bool proc_sleep(VM *vm) {
	unsigned int val = Stack_pop(&vm->stack);
	printf("SLEEP for %d!\n", val);
	sleep(val);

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

		inst_itof, // 0x0b
		inst_addf, // 0x0c
		inst_subf, // 0x0d
		inst_multf,// 0x0e
		inst_divf, // 0x0f
	};

	bool (*procedures[8])(VM *vm) = {
		proc_sleep
	};

	unsigned int test_prog[28] = {
		0x06000005, // Skip past data section
		// DATA
		0x00000001,
		0x00000002,
		0x00000003,
		0x00000000,
		// END DATA
		0x01000001, // Load P[1] into R0
		0x02000001, // Mov R0 to R1
		0x01000002, // Load P[2] into R0
		0x02000002, // Mov R0 to R2
		0x01000003, // Load P[3] into R0
		0x02000003, // Mov R0 to R3
		0x02003004, // Mov R3 to R4 for use as target value in loop
		0x01000004, // Load P[4] into R0 (0 for counter)
		0x02000005, // Mov R0 to R5 for use in cmp (counter value start 0)
		0x04001004, // Change R4 to 2 by subtracting 1
		0x08000003, // Push R3 onto stack
		0x08000002, // Push R2 onto stack
		0x08000001, // Push R1 onto stack
		0x0a000000, // Call sleep
		0x0a000000, // Call sleep
		0x0a000000, // Call sleep
		0x05004005, // CMP R4 and R5 (R4 is loop limit and R5 is current val)
		0x07000003, // Jump past the return jmp if we've done enough loops
		0x03001005, // Add 1 to R5 to increment counter
		0x0600fff7, // Jump back to pushes to repeat sleep loop
	};


	printf("Test VM\n");
	VM vm = VM_new(16);
	VM_set_registers_size(&vm, 16);
	VM_set_itable(&vm, itable, 16);
	VM_set_procedures(&vm, procedures, 8);
	VM_load_program(&vm, test_prog, 28);
	VM_run_program(&vm);

	return 0;
}
