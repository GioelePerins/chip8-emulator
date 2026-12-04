#ifndef CHIP8_H
#define CHIP8_H

#include <stdint.h>

typedef struct {
    uint8_t RAM[4096];
    uint8_t V[16];
    uint16_t I;
    uint16_t PC;
    uint16_t stack[16];
    uint8_t SP;
    uint8_t display[64 * 32];
    uint8_t delay_timer;
    uint8_t sound_timer;
} Chip8;

// Initialization
void chip8_init(Chip8 *chip8);

// ROM loading
int chip8_load_rom(Chip8 *chip8, const char *filename);

// fetch instruction
uint16_t chip8_fetch(Chip8 *chip8);

// Instruction execution
void chip8_op_6xnn(Chip8 *chip8, uint8_t x, uint8_t nn);
void chip8_op_7xnn(Chip8 *chip8, uint8_t x, uint8_t nn);
void chip8_op_1nnn(Chip8 *chip8, uint16_t nnn);
void chip8_op_2nnn(Chip8 *chip8, uint16_t nnn);
void chip8_op_00ee(Chip8 *chip8);

// Instruction decoding
void chip8_decode(Chip8 *chip8, uint16_t opcode);

void chip8_cycle(Chip8 *chip8);

#endif