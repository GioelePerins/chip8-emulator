#include <stddef.h>
#include <stdio.h>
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

// ROM loading
int chip8_load_rom(Chip8 *chip8, const char *filename) {
    FILE* file = fopen(filename, "rb");

    if (!file) {
        return -1;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return -1;
    }

    long file_size = ftell(file);

    if (file_size == -1L || file_size <= 0) {
        fclose(file);
        return -1;
    }

    size_t rom_size = (size_t)file_size;
    size_t max_rom_size = sizeof(chip8->RAM) - 0x200;

    if (rom_size > max_rom_size) {
        fclose(file);
        return -1;
    }


    if (fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        return -1;
    }

    size_t bytes_read = fread(&chip8->RAM[0x200], 1, rom_size, file);

    if (bytes_read != rom_size) {
        fclose(file);
        return -1;
    }

    if (fclose(file) != 0) {
        return -1;
    }

    chip8->PC = 0x200;


    return 0;
}

uint16_t chip8_fetch(Chip8 *chip8) {
    uint16_t opcode = ((uint16_t)chip8->RAM[chip8->PC] << 8) | chip8->RAM[chip8->PC + 1];
    chip8->PC += 2;
    return opcode;
}
