#include "cpu.h"
#include <iostream>
#include <vector>

int main() {
    CPU cpu;

    // We want to write a small assembly program:
    // 1. Load data from memory address 0x20 into R1
    // 2. Load data from memory address 0x21 into R2
    // 3. Add R1 and R2, store result in R0
    // 4. Store R0 into memory address 0x22
    // 5. Halt
    
    // Instruction encoding helper:
    // LOAD reg, addr: Opcode 0x3 | reg (3 bits) | addr (9 bits)
    // STORE reg, addr: Opcode 0x4 | reg (3 bits) | addr (9 bits)
    // ADD dest, src: Opcode 0x1 | dest (3 bits) | src (3 bits) | 0 (6 bits)
    // HALT: Opcode 0x0 | 0 (12 bits)

    // Let's pre-load memory addresses 0x20 and 0x21 with numbers 15 and 25
    cpu.set_memory(0x20, 15);
    cpu.set_memory(0x21, 25);

    std::vector<uint8_t> program = {
        // LOAD R1, 0x20 -> Opcode 3, Reg 1, Addr 0x20 -> 0x32, 0x20
        0x32, 0x20,
        // LOAD R2, 0x21 -> Opcode 3, Reg 2, Addr 0x21 -> 0x34, 0x21
        0x34, 0x21,
        // ADD R0, R1 -> Opcode 1, Dest 0, Src 1, Unused 0 -> 0x10, 0x40
        // Wait: Opcode (4) = 1 (0001), Dest (3) = 0 (000), Src (3) = 1 (001) -> 0001 0000 0001 0000 = 0x1010? 
        // Let's trace encoding in CPU::step():
        // ir = (high << 8) | low
        // opcode = (ir >> 12) & 0x0F
        // regA   = (ir >> 9) & 0x07
        // regB   = (ir >> 6) & 0x07
        // So for ADD regA(0), regB(1): opcode=1, regA=0, regB=1 -> 0001 000 001 000000 = 0x1040
        0x10, 0x40,
        // ADD R0, R2 -> Opcode 1, Dest 0, Src 2 -> 0001 000 010 000000 = 0x1080 (Let's add R1 and R2 into R0: R0 = R1 + R2)
        // Wait, let's do R0 = R1 + R2:
        // Opcode=1, Dest=0 (R0), Src=1 (R1) -> 0x1040. Then R0 = R1 + R2 -> Opcode=1, Dest=0 (R0), Src=2 (R2) -> 0x1080.
        0x10, 0x80,
        // STORE R0, 0x22 -> Opcode 4, Reg 0, Addr 0x22 -> 0x40, 0x22
        0x40, 0x22,
        // HALT -> Opcode 0 -> 0x00, 0x00
        0x00, 0x00
    };

    cpu.load_program(program);

    std::cout << "Starting CPU Execution..." << std::endl;
    cpu.dump_state();

    cpu.run();

    std::cout << "\nExecution Finished." << std::endl;
    cpu.dump_state();

    std::cout << "Result at memory[0x22]: " << (int)cpu.get_memory(0x22) << " (Expected: 40)" << std::endl;

    return 0;
}
