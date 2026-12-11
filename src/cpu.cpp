#include "cpu.h"
#include <iostream>
#include <iomanip>

CPU::CPU() {
    reset();
}

void CPU::reset() {
    for (int i = 0; i < 8; ++i) {
        registers[i] = 0;
    }
    pc = 0;
    ir = 0;
    for (int i = 0; i < 256; ++i) {
        memory[i] = 0;
    }
    halted = false;
}

bool CPU::step() {
    if (halted) {
        return false;
    }

    // Fetch: A 16-bit instruction is stored across two bytes in memory (Big-Endian or Little-Endian, let's say Byte 0 = High Byte, Byte 1 = Low Byte, or simple 16-bit word).
    // Let's assume instructions are 16-bit words stored in memory at pc and pc+1.
    if (pc + 1 >= 256) {
        halted = true;
        return false;
    }

    uint8_t high_byte = memory[pc];
    uint8_t low_byte = memory[pc + 1];
    ir = (static_cast<uint16_t>(high_byte) << 8) | low_byte;
    pc += 2;

    // Decode & Execute
    // Format 1 (Register-Register / ALU): Opcode (4 bits) | Dest Reg (3 bits) | Src Reg (3 bits) | Unused (6 bits)
    // Format 2 (Memory / Jump): Opcode (4 bits) | Reg (3 bits) | Address / Immediate (9 bits)
    // To keep it clean and robust for a 16-bit instruction:
    // Bits [15:12] - Opcode (4 bits)
    // Bits [11:9]  - Reg A / Dest (3 bits)
    // Bits [8:6]   - Reg B / Src (3 bits)
    // Bits [5:0]   - Unused or literal (6 bits)
    // For LOAD/STORE/JMP:
    // Bits [15:12] - Opcode (4 bits)
    // Bits [11:9]  - Reg (3 bits)
    // Bits [8:0]   - 9-bit memory address or immediate value

    uint8_t opcode = (ir >> 12) & 0x0F;
    uint8_t regA   = (ir >> 9) & 0x07;
    uint8_t regB   = (ir >> 6) & 0x07;
    uint16_t addr  = ir & 0x01FF; // 9-bit address/immediate

    switch (opcode) {
        case HALT:
            halted = true;
            break;

        case ADD:
            registers[regA] = registers[regA] + registers[regB];
            break;

        case SUB:
            registers[regA] = registers[regA] - registers[regB];
            break;

        case LOAD:
            // Load value from memory address 'addr' into 'regA'
            if (addr < 256) {
                registers[regA] = memory[addr];
            } else {
                registers[regA] = 0;
            }
            break;

        case STORE:
            // Store lower byte of register 'regA' into memory address 'addr'
            if (addr < 256) {
                memory[addr] = static_cast<uint8_t>(registers[regA] & 0xFF);
            }
            break;

        case JMP:
            // Jump to memory address 'addr' (pc = addr)
            pc = static_cast<uint8_t>(addr & 0xFF);
            break;

        default:
            std::cerr << "Unknown opcode: 0x" << std::hex << (int)opcode << std::endl;
            halted = true;
            return false;
    }

    return !halted;
}

void CPU::run(int max_steps) {
    int steps = 0;
    while (!halted && steps < max_steps) {
        step();
        steps++;
    }
}

void CPU::load_program(const std::vector<uint8_t>& program) {
    for (size_t i = 0; i < program.size() && i < 256; ++i) {
        memory[i] = program[i];
    }
}

uint16_t CPU::get_register(int reg) const {
    if (reg >= 0 && reg < 8) return registers[reg];
    return 0;
}

void CPU::set_register(int reg, uint16_t val) {
    if (reg >= 0 && reg < 8) registers[reg] = val;
}

uint8_t CPU::get_memory(uint8_t address) const {
    return memory[address];
}

void CPU::set_memory(uint8_t address, uint8_t val) {
    memory[address] = val;
}

uint8_t CPU::get_pc() const {
    return pc;
}

void CPU::set_pc(uint8_t new_pc) {
    pc = new_pc;
}

bool CPU::is_halted() const {
    return halted;
}

void CPU::dump_state() const {
    std::cout << "=== CPU State ===" << std::endl;
    std::cout << "PC: 0x" << std::hex << std::setw(2) << std::setfill('0') << (int)pc 
              << " | IR: 0x" << std::setw(4) << std::setfill('0') << ir 
              << " | Halted: " << (halted ? "true" : "false") << std::endl;
    std::cout << "Registers:" << std::endl;
    for (int i = 0; i < 8; ++i) {
        std::cout << "  R" << i << ": 0x" << std::setw(4) << std::setfill('0') << registers[i] 
                  << " (" << std::dec << registers[i] << ")" << std::endl;
    }
    std::cout << "Memory (First 16 bytes):" << std::endl;
    for (int i = 0; i < 16; ++i) {
        std::cout << " 0x" << std::hex << std::setw(2) << std::setfill('0') << (int)memory[i];
    }
    std::cout << std::endl << "=================" << std::dec << std::endl;
}
