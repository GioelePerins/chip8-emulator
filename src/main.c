#include <stdio.h>
#include "chip8.h"


int main(void) {
    Chip8 chip;
    chip8_init(&chip);

    // int tests_passed = 0;
    // int test_total = 0;

    // test_total++;
    // if (chip.PC == 0x200) {
    //     tests_passed++;
    // }

    // test_total++;
    // if (chip.I == 0) {
    //     tests_passed++;
    // }

    // test_total++;
    // if (chip.SP == 0) {
    //     tests_passed++;
    // }

    // test_total++;
    // if (chip.delay_timer == 0) {
    //     tests_passed++;
    // }

    // test_total++;
    // if (chip.sound_timer == 0) {
    //     tests_passed++;
    // }

    // test_total++;
    // if (chip.V[0] == 0 && chip.V[15] == 0) {
    //     tests_passed++;
    // }

    // test_total++;
    // if (chip.RAM[0] == 0 && chip.RAM[4095] == 0) {
    //     tests_passed++;
    // }

    // test_total++;
    // if (chip.display[0] == 0 && chip.display[2047] == 0) {
    //     tests_passed++;
    // }

    // printf("CHIP-8 initialization tests\n---------------------------\n");
    // printf("Test superati: %d/%d\n", tests_passed, test_total);

    // test_total = 0;
    // tests_passed = 0;
    // int load = chip8_load_rom(&chip, "roms/test.ch8");

    // test_total++;
    // if (load == 0) {
    //     tests_passed++;
    // }

    // for (size_t i = 0x200; i <= 0x205; i++) {
    //     printf("%02X ", chip.RAM[i]);
    // }
    // printf("\n");
    

    // chip8_decode(&chip, 0x60FA);  // V0 = 0xFA
    // chip8_decode(&chip, 0x7005);  // V0 += 0x05
    // chip8_decode(&chip, 0x1234);  // PC = 0x234

    // printf("V0: 0x%02X\n", chip.V[0]);
    // printf("PC: 0x%03X\n", chip.PC);


    // int load = chip8_load_rom(&chip, "roms/cycle_test.ch8");

    // if (load != 0) {
    //     printf("Error loading ROM\n");
    //     return 1;
    // }

    // for (int i = 0; i < 3; i++) {
    //     chip8_cycle(&chip);
    // }

    // printf("V0: 0x%02X\n", chip.V[0]);
    // printf("V1: 0x%02X\n", chip.V[1]);
    // printf("PC: 0x%03X\n", chip.PC);


    int load = chip8_load_rom(&chip, "roms/call_test.ch8");

    if (load != 0) {
        printf("Error loading ROM\n");
        return 1;
    }


    chip.RAM[0x300] = 0x61;
    chip.RAM[0x301] = 0x05;

    chip.RAM[0x302] = 0x00;
    chip.RAM[0x303] = 0xEE;

    for (int i = 0; i < 4; i++) {
        chip8_cycle(&chip);
    }

    printf("V0: 0x%02X\n", chip.V[0]);
    printf("V1: 0x%02X\n", chip.V[1]);
    printf("PC: 0x%03X\n", chip.PC);
    printf("SP: %u\n", chip.SP);

    return 0;
}