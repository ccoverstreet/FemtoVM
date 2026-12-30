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



