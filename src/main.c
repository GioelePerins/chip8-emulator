#include <stdio.h>
#include "chip8.h"


int main(void) {
    Chip8 chip;
    chip8_init(&chip);

    int tests_passed = 0;
    int test_total = 0;

    test_total++;
    if (chip.PC == 0x200) {
        tests_passed++;
    }

    test_total++;
    if (chip.I == 0) {
        tests_passed++;
    }

    test_total++;
    if (chip.SP == 0) {
        tests_passed++;
    }

    test_total++;
    if (chip.delay_timer == 0) {
        tests_passed++;
    }

    test_total++;
    if (chip.sound_timer == 0) {
        tests_passed++;
    }

    test_total++;
    if (chip.V[0] == 0 && chip.V[15] == 0) {
        tests_passed++;
    }

    test_total++;
    if (chip.RAM[0] == 0 && chip.RAM[4095] == 0) {
        tests_passed++;
    }

    test_total++;
    if (chip.display[0] == 0 && chip.display[2047] == 0) {
        tests_passed++;
    }

    printf("CHIP-8 initialization tests\n---------------------------\n");
    printf("Test superati: %d/%d\n", tests_passed, test_total);
    return 0;
}