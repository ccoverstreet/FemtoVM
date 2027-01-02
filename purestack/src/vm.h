#pragma once

#include <stdlib.h>

#include "./stack.h"

typedef struct FemtoVM FemtoVM;

struct FemtoVM {
	Stack stack;
	size_t stack_size;
	uint32_t *ram;
	size_t ram_size;
	uint32_t *prog;
	size_t prog_size;

	size_t pc;
};

FemtoVM FemtoVM_new(size_t stack_size, size_t ram_size) {
	Stack stack = Stack_new(stack_size);
	uint32_t *ram = calloc(ram_size, sizeof(uint32_t));

	FemtoVM vm = {
		stack, stack_size,
		ram, ram_size,
		NULL, 0,
		0
	};

	return vm;
}

int FemtoVM_delete(FemtoVM *vm) {
	Stack_delete(&vm->stack);
	free(vm->ram);
	//free(vm->prog);

	return 0;
}

void FemtoVM_load_program(FemtoVM *vm, uint32_t *prog, size_t prog_size) {
	vm->prog = prog;
	vm->prog_size = prog_size;
}

int FemtoVM_push(FemtoVM *vm) {
	if (vm->pc >= vm->prog_size - 1) return 1;

	if (Stack_push(&vm->stack, vm->prog[vm->pc+1])) return 1;
	vm->pc = vm->pc + 2;

	return 0;
}

int FemtoVM_pop(FemtoVM *vm, uint32_t *dest) {
	uint32_t val;
	if (Stack_pop(&vm->stack, &val)) return 1;

	*dest = val;

	vm->pc++;

	return 0;
}

int FemtoVM_load(FemtoVM *vm) {
	uint32_t addr;
	if (Stack_pop(&vm->stack, &addr)) return 1;

	if (addr >= vm->ram_size) return 1;

	uint32_t val = vm->ram[addr];

	if (Stack_push(&vm->stack, val)) return 2;

	vm->pc++;
	return 0;
}

int FemtoVM_store(FemtoVM *vm) {
	uint32_t addr, val;
	if (Stack_pop(&vm->stack, &val)) return 1;
	if (Stack_pop(&vm->stack, &addr)) return 2;

	if (addr >= vm->ram_size) return 3;
	vm->ram[addr] = val;

	vm->pc++;

	return 0;
}

int FemtoVM_jmp(FemtoVM *vm) {
	if (vm->pc + 1 >= vm->prog_size) return 1;

	int32_t jmp_delta = vm->prog[vm->pc+1];

	if (vm->pc + jmp_delta >= vm->prog_size) return 2;

	vm->pc = vm->pc + jmp_delta;

	return 0;
}

int FemtoVM_jmpz(FemtoVM *vm) {
	if (vm->pc + 1 >= vm->prog_size) return 1;

	int32_t jmp_delta = vm->prog[vm->pc+1];

	int32_t val;
	if (Stack_pop(&vm->stack, &val)) return 2;

	if (vm->pc + jmp_delta >= vm->prog_size) return 3;

	if (val != 0) {
		vm->pc = vm->pc + 2;
		return 0;
	};

	vm->pc = vm->pc + jmp_delta;

	return 0;
}

int FemtoVM_add(FemtoVM *vm) {
	uint32_t a, b;
	if (Stack_pop(&vm->stack, &b)) return 1;
	if (Stack_pop(&vm->stack, &a)) return 2;

	if (Stack_push(&vm->stack, a + b)) return 3;
	vm->pc++;

	return 0;
}

int FemtoVM_sub(FemtoVM *vm) {
	uint32_t a, b;
	if (Stack_pop(&vm->stack, &b)) return 1;
	if (Stack_pop(&vm->stack, &a)) return 2;

	if (Stack_push(&vm->stack, a - b)) return 3;

	vm->pc++;

	return 0;
}


void FemtoVM_print_stack(FemtoVM *vm) {
	printf("Stack:\n");
	for (int i = 0; i < vm->stack_size; i++) {
		printf("%d: %x\n", i, vm->stack.stack[i]);
	}
}

void FemtoVM_print_ram(FemtoVM *vm) {
	printf("RAM:\n");
	for (int i = 0; i < vm->ram_size; i++) {
		printf("%d: %x\n", i, vm->ram[i]);
	}
}


int FemtoVM_execute(FemtoVM *vm) {
	uint32_t bytecode = vm->prog[vm->pc];
	printf("\n");

	printf("%d -> %x\n", vm->pc, vm->prog[vm->pc]);

	switch (bytecode) {
		case 0:
			printf("NOOP\n");
			vm->pc++;
			break;
		case 1:
			printf("PUSH\n");
			if (FemtoVM_push(vm)) return 1;;
			break;
		case 2:
			printf("POP\n");
			uint32_t val;
			if (FemtoVM_pop(vm, &val)) return 2;
			break;
		case 3:
			printf("LOAD\n");
			if (FemtoVM_load(vm)) return 3;
			break; 
		case 4:
			printf("STORE\n");
			if (FemtoVM_store(vm)) return 4;
			break;
		case 5:
			printf("JMP\n");
			if (FemtoVM_jmp(vm)) return 5;
			break;
		case 6:
			printf("JMPZ\n");
			if (FemtoVM_jmpz(vm)) return 6;
			break;
		case 7: 
			printf("ADD\n");
			if (FemtoVM_add(vm)) return 7;
			break;
		case 8:
			printf("SUB\n");
			if (FemtoVM_sub(vm)) return 7;
			break;
	}

	return 0;
}

int FemtoVM_run_program(FemtoVM *vm) {
	while (vm->pc < vm->prog_size) {
		FemtoVM_print_stack(vm);
		FemtoVM_print_ram(vm);
		int ret = FemtoVM_execute(vm);
		if (ret) return ret;
	}
	FemtoVM_print_stack(vm);
	FemtoVM_print_ram(vm);

	return 0;
}


