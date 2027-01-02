#include "./vm.h"

#include <stdio.h>

bool inst_noop(VM *vm, unsigned int operand) {
	vm->pc++;
	return false;
}

// Will always load value into register 0
bool inst_ldr(VM *vm, unsigned int operand) {
	VM_load_register(vm, operand);
	vm->pc++;
	
	return false;
}

bool inst_mov(VM *vm, unsigned int operand) {
	// Each is 12 bits long
	size_t src = (operand & 0x00fff000) >> 12;
	size_t dest = (operand & 0x00000fff);

	if (VM_mov(vm, src, dest)) return true;

	vm->pc++;
		
	return false;
}

bool inst_add(VM *vm, unsigned int operand) {
	// src is first and is added to  dest
	size_t src = (operand & 0x00fff000) >> 12;
	size_t dest = (operand & 0x00000fff);

	if (VM_add(vm, src, dest)) return true;

	vm->pc++;

	return false;
}


bool inst_sub(VM *vm, unsigned int operand) {
	size_t src = (operand & 0x00fff000) >> 12;
	size_t dest = (operand & 0x00000fff);

	if (VM_sub(vm, src, dest)) return true;

	vm->pc++;

	return false;
}

// Compares the value in two registers and places
// either a 0 if the src value is greater than destination 
// or a one otherwise if >=
bool inst_cmp(VM *vm, unsigned int operand) {
	size_t src = (operand & 0x00fff000) >> 12;
	size_t dest = (operand & 0x00000fff);

	if (VM_cmp(vm, src, dest)) return true;

	vm->pc++;

	return false;
}

bool inst_jmp(VM *vm, unsigned int operand) {
	int jmp = (short)(operand & 0x0000ffff);
	size_t pc = vm->pc;
	if (pc + jmp >= vm->program_size
			|| pc + jmp < 0) return true;

	vm->pc = vm->pc + jmp;


	return false;
}

bool inst_jmpc(VM *vm, unsigned int operand) {
	int jmp = (short)(operand & 0x0000ffff);
	size_t pc = vm->pc;

	// If cmp flag is not raised
	if (!vm->registers[0]) {
		vm->pc++;
		return false;
	}

	if (pc + jmp >= vm->program_size
			|| pc + jmp < 0) return true;

	vm->pc = vm->pc + jmp;


	return false;
}

bool inst_push(VM *vm, unsigned int operand) {
	if (VM_push(vm, operand)) return true;

	vm->pc++;

	return false;
}

bool inst_pop(VM *vm, unsigned int operand) {
	if (VM_pop(vm, operand)) return true;

	vm->pc++;

	return false;
}

bool inst_call(VM *vm, unsigned int operand) {
	if (operand >= vm->procedures_size) return true;

	if (vm->procedures[operand](vm)) return true;

	vm->pc++;

	return false;
}

bool inst_itof(VM *vm, unsigned int operand) {
	return false;
}

bool inst_addf(VM *vm, unsigned int operand) {
	size_t src = (operand & 0x00fff000) >> 12;
	size_t dest = (operand & 0x00000fff);
	
	float s = vm->registers[src];
	float d = vm->registers[dest];

	vm->registers[dest] = d + s;
	return false;
}

bool inst_subf(VM *vm, unsigned int operand) {
	size_t src = (operand & 0x00fff000) >> 12;
	size_t dest = (operand & 0x00000fff);
	
	float s = vm->registers[src];
	float d = vm->registers[dest];

	vm->registers[dest] = d - s;
	return false;
}

bool inst_multf(VM *vm, unsigned int operand) {
	size_t src = (operand & 0x00fff000) >> 12;
	size_t dest = (operand & 0x00000fff);
	
	float s = vm->registers[src];
	float d = vm->registers[dest];

	vm->registers[dest] = d * s;
	return false;
}

bool inst_divf(VM *vm, unsigned int operand) {
	size_t src = (operand & 0x00fff000) >> 12;
	size_t dest = (operand & 0x00000fff);

	
	float s = vm->registers[src];
	float d = vm->registers[dest];

	if (s == 0.0) return true;

	vm->registers[dest] = d / s;
	return false;
}
