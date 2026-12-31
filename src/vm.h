#pragma once

#include <stdlib.h>
#include "./stack.h"

typedef struct VM VM;

struct VM {
	unsigned int *registers;
	size_t registers_size;
	bool (**itable)(VM *vm, unsigned int operand); 
	size_t itable_size; // Max is 16
	bool (**procedures)(VM *VM);
	size_t procedures_size;
	unsigned int *program;
	size_t program_size;
	Stack stack;

	size_t opcode_bytes; // Number of bytes per opcode
	size_t pc; // Program counter
	size_t sp; // Stack counter
};


VM VM_new(size_t stack_size) ;
void VM_set_registers_size(VM *vm, size_t size); // Must be 4096 or less
void VM_set_itable(
		VM *vm, bool (**itable)(VM *vm, unsigned int operand),
		size_t itable_size);
void VM_set_procedures(
		VM *vm, bool (**procedures)(VM *vm),
		size_t procedures_size);
void VM_load_program(
		VM *vm, 
		unsigned int *program_contents,
		unsigned int program_size) ;
void VM_set_opcode_bytes(VM *vm, size_t opcode_bytes);
void VM_set_pc(VM *vm, size_t pc);

bool VM_execute(VM *vm); // Executes one instruction if possible
bool VM_run_program(VM *vm); // Continously executes until stop flag

void VM_print_registers(VM *vm);
void VM_print_stack(VM *vm);

bool VM_load_register(VM *vm, size_t address); // Address is where in the program the value is stored
bool VM_mov(VM *vm, size_t src_ind, size_t dest_ind);

bool VM_add(VM *vm, size_t src_ind, size_t dest_ind);
bool VM_sub(VM *vm, size_t src_ind, size_t dest_ind);

bool VM_cmp(VM *vm, size_t src_ind, size_t dest_ind);


bool VM_push(VM *vm, size_t src_reg);
bool VM_pop(VM *vm, size_t dst_reg);



