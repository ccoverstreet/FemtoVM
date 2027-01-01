#pragma once

#include "./vm.h"


bool inst_noop(VM *vm, unsigned int operand);
bool inst_ldr(VM *vm, unsigned int operand);
bool inst_mov(VM *vm, unsigned int operand);
bool inst_add(VM *vm, unsigned int operand);  // Unsigned 32
bool inst_sub(VM *vm, unsigned int operand);  // Unsigned 32
bool inst_cmp(VM *vm, unsigned int operand);
bool inst_jmp(VM *vm, unsigned int operand);
bool inst_jmpc(VM *vm, unsigned int operand);
bool inst_push(VM *vm, unsigned int operand);
bool inst_pop(VM *vm, unsigned int operand);
bool inst_call(VM *vm, unsigned int operand);
bool inst_itof(VM *vm, unsigned int operand);
bool inst_addf(VM *vm, unsigned int operand);
bool inst_subf(VM *vm, unsigned int operand);
bool inst_multf(VM *vm, unsigned int operand);
bool inst_divf(VM *vm, unsigned int operand);




// NOT IMPLEMENETD
bool inst_jr(VM *vm, unsigned int operand);
bool inst_ja(VM *vm, unsigned int operand);
bool inst_jnz(VM *vm, unsigned int operand); // Jump not zero
bool inst_jlt(VM *vm, unsigned int operand); // Jump less than
