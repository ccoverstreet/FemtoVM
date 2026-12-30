#include "./vm.h"

bool inst_noop(VM *vm, unsigned int operand) {
	vm->pc = vm->pc++;
	return 0;
}
