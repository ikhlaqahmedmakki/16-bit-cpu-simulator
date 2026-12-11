#ifndef CPU_H
#define CPU_H

#include <cstdint>
#include <vector>
#include <string>

class CPU {
public:
    // Instruction Set Opcodes
    enum Opcode {
        HALT  = 0x0,
        ADD   = 0x1,
        SUB   = 0x2,
        LOAD  = 0x3,
        STORE = 0x4,
        JMP   = 0x5
    };

    CPU();

    // Reset CPU state
    void reset();

    // Execute a single instruction
    bool step();

    // Run until HALT or max steps reached
    void run(int max_steps = 1000);

    // Load program into memory starting at address 0
    void load_program(const std::vector<uint8_t>& program);

    // Getters for inspection and testing
    uint16_t get_register(int reg) const;
    void set_register(int reg, uint16_t val);
    uint8_t get_memory(uint8_t address) const;
    void set_memory(uint8_t address, uint8_t val);
    uint8_t get_pc() const;
    void set_pc(uint8_t pc);
    bool is_halted() const;

    // Dump CPU state to console
    void dump_state() const;

private:
    uint16_t registers[8]; // R0 through R7
    uint8_t pc;            // Program Counter
    uint16_t ir;           // Instruction Register
    uint8_t memory[256];   // 256 bytes memory
    bool halted;
};

#endif // CPU_H
