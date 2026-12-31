#include "./vm.h"

#include <stdio.h>

VM VM_new(size_t stack_size) {
	VM v = VM{};

	Stack s = Stack_new(stack_size);

	v.stack = s;

	return v;
}

void VM_set_registers_size(VM *vm, size_t size) {
	vm->registers = (unsigned int *)calloc(size, sizeof(unsigned int));
	vm->registers_size = size;
}

void VM_set_itable(
		VM *vm, bool (**itable)(VM *vm, unsigned int operand), size_t itable_size) {
	vm->itable = itable;
	vm->itable_size = itable_size;
}

void VM_set_procedures(
		VM *vm, bool (**procedures)(VM *vm),
		size_t procedures_size) {
	vm->procedures = procedures;
	vm->procedures_size = procedures_size;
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


	printf("\nPC=%d -> %x: %x\n\n", vm->pc, inst, operand);

	bool ret = vm->itable[inst](vm, operand);

	return ret;
}

bool VM_run_program(VM *vm) {
	while (vm->pc < vm->program_size) {
		VM_print_registers(vm);
		VM_print_stack(vm);
		if (VM_execute(vm)) {
			printf("Error while executing\n");
			break;
		}
	}
	printf("FINAL:\n");

	VM_print_registers(vm);
	VM_print_stack(vm);

	return false;
}

void VM_print_registers(VM *vm) {
	for (size_t i = 0; i < vm->registers_size; i++)	{
		printf("R%d: %x or %d\n", i, vm->registers[i], vm->registers[i]);
	}
}

void VM_print_stack(VM *vm) {
	for (size_t i = 0; i < vm->stack.size; i++) {
		printf("S%d: %x or %d\n", i, vm->stack.stack[i], vm->stack.stack[i]);
	}
}

bool VM_load_register(VM *vm, size_t address) {
	if (address >= vm->program_size) {
		return true;
	}

	vm->registers[0] = vm->program[address];
	return false;
}

bool VM_mov(VM *vm, size_t src_ind, size_t dest_ind) {
	if (src_ind >= vm->registers_size || dest_ind >= vm->registers_size) {
		return true;
	}

	vm->registers[dest_ind] = vm->registers[src_ind];
	return false;
}

bool VM_add(VM *vm, size_t src_ind, size_t dest_ind) {
	if (src_ind >= vm->registers_size || dest_ind >= vm->registers_size) {
		return true;
	}

	vm->registers[dest_ind] = vm->registers[dest_ind] + vm->registers[src_ind];
	return false;
}

bool VM_sub(VM *vm, size_t src_ind, size_t dest_ind) {
	if (src_ind >= vm->registers_size || dest_ind >= vm->registers_size) {
		return true;
	}

	vm->registers[dest_ind] = vm->registers[dest_ind] - vm->registers[src_ind];
	return false;
}

bool VM_cmp(VM *vm, size_t src_ind, size_t dest_ind) {
	if (src_ind >= vm->registers_size || dest_ind >= vm->registers_size) {
		return true;
	}

	if (vm->registers[dest_ind] < vm->registers[src_ind]) {
		vm->registers[0] = 0;
	} else {
		vm->registers[0] = 1;
	}

	return false;
}



bool VM_push(VM *vm, size_t src_reg) {
	if (src_reg >= vm->registers_size) {
		return true;
	}

	unsigned int val = vm->registers[src_reg];

	return Stack_push(&vm->stack, val);
}


bool VM_pop(VM *vm, size_t dest_reg) {
	if (dest_reg >= vm->registers_size) {
		return true;
	}

	unsigned int val = Stack_pop(&vm->stack);

	vm->registers[dest_reg] = val;

	return false;
}

