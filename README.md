# FemtoVM

Update:
Switching to a stack+ram approach. The register design is more compact in terms of execution, but is a bit harder to use as a target. Since I want to use the stack anyways to integrate external procedure calls, this seems like the better approach

---

FemtoVM hopefully will be an extremely lightweight virtual machine (32-bit) that can be extended with registered procedures. It is loosely based on CPU designs, but has a very stripped down instruction set (currently about 10). One of these instructions is the `call` instruction which calls a user defined procedure function from a lookup table. These functions can do anything from arithmetic using the VMs stack to interact with other instructions in the program, run hardware related functions (ex. sleep), or anything you can come up with. As long as the function is defined in the lookup table, call will be able to pass execution to the function. The convention for passing arguments to these procedures is to push all arguments onto the stack prior to call.

The goal is to have a lightweight VM running on something like an Arduino that takes up very little space and has comparably small program sizes. If an embedded device exposes all functionality to the VM, the operation of the device can be fully controlled by a program run by the VM. I may need to add some form of heap to the VM if I want to work with arrays since pushing/popping many values quickly consumes stack space and is less nice to work with in procedures. A simple heap could be a linked list of pointers to memory allocated by malloc/calloc or a large array with a lookup table for data pointers.

Structure
- All instructions, registers, program and stack locations are 32-bit unsigned integers
- The instruction table and program must be loaded into the VM prior to running
- The program section is just an array of 32-bit unsigned integers
    - Each instruction consists of 1 op code (most significant byte) followed by 3 operand bytes
    - With this setup, 256 native instructions can be supported
        - Need to choose carefully to prevent bloat and make compilation simple



## TODO

- Make some form of basic assembly to make it easier to write programs
- Native float support?
- More options for comparisons
- Convention for exporting procedure definitions for use in compilers/scripts
    - Mapping procedures to their respective call index
- Do we need a heap?
    - We would be pushing register values to the heap similar to the stack
    - How do we define the pointers?
    - The stack is quite powerful since an array could be stored for a procedure in reverse order
        - Array = [1, 2, 3, 4]
        - Push 4, Push 3, Push 2, Push 1, Push 4 (length of array)
        - The consuming function would pop the first value to see the length of the array and then can allocate the proper memory and pop the rest of the array values before pushing the output back onto the stack.
        - Array procedure libraries would basically speak through the stack to each other with little excursions in the VM's native instructions for branch handling/argument setup.
- How do we handle compilation with these procedures?
    - Do procedures need to have written contracts describing their stack expectations?
    - Simple procedures that just perform a distinct action separate from the VM are simple to compile down since they would become a single call instruction
    - Array library example
        - Procedures
            - Array_mult
            - Array_print
            - Stack format is reverse array order + array size
                - For mult there is an additional multiplier [arr, size, mult]
        - Program would populate the stack with the array data
        - Array mult is called and then repopulates the stack with the updated array values
        - Array print takes these values and them prints them to some display
        - In the scripting language
            ```
                arr = [1, 2, 3] // would likely just
                arr_2 = arr_mult(arr, 3) // Multiply by 3
                arr_print(arr_2)
            ```
        - Would compile down to 
            ```
                LDR everything from program onto the stack (LDR + push)
                PUSH arr size onto stack
                CALL arr_mult procedure on current state
                CALL arr_print procedure on current state
            ```
        - How do we know what to compile down to?
            - Each program would have to define it's own procedure table + provide the mapping
        - How do we know whether to use the stack or just use registers?
            - Maybe basic types prefer registers and complex types + anything that is used in a procedure use stack
- Haven't even considered strings yet. Maybe just hardcoded strings in the data section


## Example Setup, Program, and Usage

- Defined in C file

```C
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
```

