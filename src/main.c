#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "chip8.h"


int main(void) {

    srand((unsigned int)time(NULL));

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


    // int load = chip8_load_rom(&chip, "roms/call_test.ch8");

    // if (load != 0) {
    //     printf("Error loading ROM\n");
    //     return 1;
    // }


    // chip.RAM[0x300] = 0x61;
    // chip.RAM[0x301] = 0x05;

    // chip.RAM[0x302] = 0x00;
    // chip.RAM[0x303] = 0xEE;

    // for (int i = 0; i < 4; i++) {
    //     chip8_cycle(&chip);
    // }

    // printf("V0: 0x%02X\n", chip.V[0]);
    // printf("V1: 0x%02X\n", chip.V[1]);
    // printf("PC: 0x%03X\n", chip.PC);
    // printf("SP: %u\n", chip.SP);


    // int load = chip8_load_rom(&chip, "roms/family_8_test.ch8");

    // if (load != 0) {
    //     printf("Error loading ROM\n");
    //     return 1;
    // }

    // for (int i = 0; i < 6; i++) {
    //     chip8_cycle(&chip);
    // }

    // printf("V1: 0x%02X\n", chip.V[1]);
    // printf("V2: 0x%02X\n", chip.V[2]);
    // printf("PC: 0x%03X\n", chip.PC);

    // chip.RAM[0x200] = 0x61; // 610A: V1 = 10
    // chip.RAM[0x201] = 0x0A;

    // chip.RAM[0x202] = 0x62; // 6205: V2 = 5
    // chip.RAM[0x203] = 0x05;

    // chip.RAM[0x204] = 0x81; // 8125: V1 = V1 - V2
    // chip.RAM[0x205] = 0x25;

    // chip.RAM[0x206] = 0x61; // 6105: V1 = 5
    // chip.RAM[0x207] = 0x05;

    // chip.RAM[0x208] = 0x62; // 620A: V2 = 10
    // chip.RAM[0x209] = 0x0A;

    // chip.RAM[0x20A] = 0x81; // 8125: V1 = V1 - V2
    // chip.RAM[0x20B] = 0x25;

    // chip.RAM[0x20C] = 0x6F; // 6F05: VF = 5
    // chip.RAM[0x20D] = 0x05;

    // chip.RAM[0x20E] = 0x62; // 620A: V2 = 10
    // chip.RAM[0x20F] = 0x0A;

    // chip.RAM[0x210] = 0x8F; // 8F25: VF = VF - V2
    // chip.RAM[0x211] = 0x25;

    //3xnn e 4xnn
    // int limit = 5;
    // chip.RAM[0x200] = 0x60; // 6005: V0 = 5
    // chip.RAM[0x201] = 0x05;

    // chip.RAM[0x202] = 0x30; // 3005: salta se V0 == 5
    // chip.RAM[0x203] = 0x05;

    // chip.RAM[0x204] = 0x60; // 600A: V0 = 10 (da saltare)
    // chip.RAM[0x205] = 0x0A;

    // chip.RAM[0x206] = 0x40; // 4005: salta se V0 != 5
    // chip.RAM[0x207] = 0x05;

    // chip.RAM[0x208] = 0x60; // 600F: V0 = 15 (da saltare)
    // chip.RAM[0x209] = 0x0F;

    // for (int i = 0; i < limit - 1; i++) {
    //     chip8_cycle(&chip);
    //     printf("V0: 0x%02X\n", chip.V[0]);
    //     // printf("V2: 0x%02X\n", chip.V[2]);
    //     // printf("VF: 0x%03X\n", chip.V[15]);
        // printf("PC: 0x%03X\n", chip.PC);

    // }

    printf("0x050: 0x%02X\n", chip.RAM[0x050]);
    printf("0x051: 0x%02X\n", chip.RAM[0x051]);
    printf("0x055: 0x%02X\n", chip.RAM[0x055]);
    printf("0x073: 0x%02X\n", chip.RAM[0x073]);
    printf("0x09F: 0x%02X\n", chip.RAM[0x09F]);
    
    
    return 0;
}