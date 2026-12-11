#include "cpu.h"
#include <iostream>
#include <cassert>
#include <vector>

void test_arithmetic() {
    CPU cpu;
    // Test ADD and SUB
    // Set R1 = 50, R2 = 30
    cpu.set_register(1, 50);
    cpu.set_register(2, 30);

    // Program:
    // ADD R1, R2 (R1 = R1 + R2 = 80) -> Opcode 1, Dest 1, Src 2 -> 0x12, 0x80
    // SUB R1, R2 (R1 = R1 - R2 = 50) -> Opcode 2, Dest 1, Src 2 -> 0x22, 0x80
    // HALT -> 0x00, 0x00
    std::vector<uint8_t> prog = {
        0x12, 0x80,
        0x22, 0x80,
        0x00, 0x00
    };
    cpu.load_program(prog);
    cpu.run();

    assert(cpu.get_register(1) == 50);
    std::cout << "test_arithmetic passed!" << std::endl;
}

void test_memory() {
    CPU cpu;
    cpu.set_memory(0x50, 123);

    // Program:
    // LOAD R3, 0x50 -> Opcode 3, Reg 3, Addr 0x50 -> 0x36, 0x50
    // STORE R3, 0x51 -> Opcode 4, Reg 3, Addr 0x51 -> 0x46, 0x51
    // HALT -> 0x00, 0x00
    std::vector<uint8_t> prog = {
        0x36, 0x50,
        0x46, 0x51,
        0x00, 0x00
    };
    cpu.load_program(prog);
    cpu.run();

    assert(cpu.get_register(3) == 123);
    assert(cpu.get_memory(0x51) == 123);
    std::cout << "test_memory passed!" << std::endl;
}

void test_jump() {
    CPU cpu;
    // Program:
    // JMP 0x04 -> Opcode 5, Addr 0x04 -> 0x50, 0x04
    // (Skipped instruction: ADD R1, R1 which would set R1=99 if executed)
    // ADD R1, R2 (with R2=10) -> Opcode 1, Dest 1, Src 2 -> 0x12, 0x80 (at 0x04)
    // HALT -> 0x00, 0x00 (at 0x06)
    cpu.set_register(2, 10);
    cpu.set_register(1, 0);

    std::vector<uint8_t> prog = {
        0x50, 0x04, // JMP 0x04
        0x12, 0x80, // skipped instruction
        0x12, 0x80, // executed instruction at 0x04 (R1 = R1 + R2 = 10)
        0x00, 0x00  // HALT at 0x06
    };
    cpu.load_program(prog);
    cpu.run();

    assert(cpu.get_register(1) == 10);
    std::cout << "test_jump passed!" << std::endl;
}

int main() {
    std::cout << "Running CPU Unit Tests..." << std::endl;
    test_arithmetic();
    test_memory();
    test_jump();
    std::cout << "All CPU tests passed successfully!" << std::endl;
    return 0;
}
