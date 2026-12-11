16-Bit CPU Simulator
======================

This project runs a 16-bit processor in C++ with 8 general purpose registers and a 256 byte memory space.

![CPU Diagram](images/cpu_diagram.png)

Instruction Set
---------------
- ADD: Add two registers
- SUB: Subtract two registers
- LOAD: Load byte from memory into register
- STORE: Store byte from register into memory
- JMP: Jump to memory address
- HALT: Stop execution

Build and Run
-------------
Run `make` to compile the simulator and test programs.
Run `make run` to execute the main program.
Run `make test` to execute the test suite.
