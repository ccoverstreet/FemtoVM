# FemtoVM

FemtoVM is an extremely lightweight virtual machine (32-bit) that can be extended with registered procedures. It is loosely based on CPU designs, but has a very stripped down instruction set (currently about 10). One of these instructions is the `call` instruction which calls a user defined procedure function from a lookup table. These functions can do anything from arithmetic using the VMs stack to interact with other instructions in the program, run hardware related functions (ex. sleep), or anything you can come up with. As long as the function is defined in the lookup table, call will be able to pass execution to the function. The convention for passing arguments to these procedures is to push all arguments onto the stack prior to call.

The goal is to have a lightweight VM running on something like an arduino that takes up very little space and has comparably small program sizes. If an embedded device exposes all functionality to the VM, the operation of the device can be fully controlled by a program run by the VM. I may need to add some form of heap to the VM if I want to work with arrays since pushing/popping many values quickly consumes stack space and is less nice to work with in procedures. A simple heap could be a linked list of pointers to memory allocated by malloc/calloc or a large array with a lookup table for data pointers.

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
        - Array procedure libraries would basically just speak through the stack to each other with little excursions in the VM's native instructions for branch handling/argument setup.

