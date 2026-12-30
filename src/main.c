#include <stdio.h>

#include "./vm.h"
#include "./instruction.h"

int main() {
	bool (*itable[16])(VM *vm, unsigned int operand) = {
		inst_noop
	};

	unsigned int test_prog[16] = {
		0x01ffffff
	};


	printf("Test VM\n");
	VM vm = VM_new(16);
	VM_set_itable(&vm, *itable, 16);
	VM_load_program(&vm, test_prog, 16);
	VM_execute(&vm);
	VM_execute(&vm);

	printf("%d\n", vm.pc);
	return 0;
}
