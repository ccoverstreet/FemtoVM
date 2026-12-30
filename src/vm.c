#include "./vm.h"

#include <stdio.h>

VM VM_new(size_t stack_size) {
	VM v = VM{};

	v.stack_size = stack_size;
	v.stack = (unsigned int *)calloc(stack_size, sizeof(unsigned int));

	return v;
}

void VM_set_itable(
		VM *vm, bool (*itable)(VM *vm, unsigned int operand), size_t itable_size) {
	vm->itable = itable;
	vm->itable_size = itable_size;
}

void VM_load_program(
		VM *vm, unsigned int *program_contents, unsigned int program_size) {
	vm->program = program_contents;
	vm->program_size = program_size;
}

void VM_set_opcode_bytes(VM *vm, size_t opcode_bytes) {
	vm->opcode_bytes = opcode_bytes;
}

void VM_set_pc(VM *vm, size_t pc) {
	vm->pc = pc;
}


bool VM_execute(VM *vm) {
	// Check if program counter is within program size limits
	if (vm->pc >= vm->program_size) {
		return true;
	}

	unsigned int val = vm->program[vm->pc];
	unsigned int inst = (val & (0xffffffff << (4 - vm->opcode_bytes))) >> (8 * 3);
	unsigned int operand = (val & 0x00ffffff);


	printf("%x: %x\n", inst, operand);

	bool ret = vm->itable[inst](vm, operand);

	return false;
}

