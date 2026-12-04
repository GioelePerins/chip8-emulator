#include <stddef.h>
#include "chip8.h"

void chip8_init(Chip8 *chip8) {

    for (size_t  i = 0; i < sizeof(chip8->RAM); i++) {
        chip8->RAM[i] = 0x00;
    }

    for (size_t  i = 0; i < sizeof(chip8->V); i++) {
        chip8->V[i] = 0x00;
    }

    for (size_t  i = 0; i < sizeof(chip8->stack) / sizeof(chip8->stack[0]); i++) {
        chip8->stack[i] = 0x00;
    }

    for (size_t  i = 0; i < sizeof(chip8->display); i++) {
        chip8->display[i] = 0x00;
    }

    chip8->I = 0x000;
    chip8->PC = 0x200;
    chip8->SP = 0x00;
    chip8->delay_timer = 0x00;
    chip8->sound_timer = 0x00;
}