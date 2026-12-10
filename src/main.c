
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "chip8.h"

void test_draw_single_pixel(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.I = 0x300;
    chip.RAM[0x300] = 0x80;

    chip.V[0] = 10;
    chip.V[1] = 5;

    chip8_op_Dxyn(&chip, 0, 1, 1);

    assert(chip.display[5 * 64 + 10] == 1);
    assert(chip.V[15] == 0);

    printf("Test single pixel: OK\n");
}

void test_draw_multiple_pixels(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.I = 0x300;
    chip.RAM[0x300] = 0xB2;

    chip.V[0] = 0;
    chip.V[1] = 0;

    chip8_op_Dxyn(&chip, 0, 1, 1);

    assert(chip.display[0] == 1);
    assert(chip.display[1] == 0);
    assert(chip.display[2] == 1);
    assert(chip.display[3] == 1);
    assert(chip.display[4] == 0);
    assert(chip.display[5] == 0);
    assert(chip.display[6] == 1);
    assert(chip.display[7] == 0);

    printf("Test multiple pixels: OK\n");
}

void test_collision(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.I = 0x300;
    chip.RAM[0x300] = 0x80;

    chip.V[0] = 10;
    chip.V[1] = 10;

    // Primo disegno
    chip8_op_Dxyn(&chip, 0, 1, 1);

    assert(chip.display[10 * 64 + 10] == 1);
    assert(chip.V[15] == 0);

    // Secondo disegno: collisione
    chip8_op_Dxyn(&chip, 0, 1, 1);

    assert(chip.display[10 * 64 + 10] == 0);
    assert(chip.V[15] == 1);

    printf("Test collision: OK\n");
}

void test_no_collision(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.I = 0x300;
    chip.RAM[0x300] = 0x80;

    chip.V[0] = 10;
    chip.V[1] = 10;

    // Pixel iniziale già acceso, ma in una posizione diversa
    chip.display[10 * 64 + 11] = 1;

    chip8_op_Dxyn(&chip, 0, 1, 1);

    assert(chip.V[15] == 0);
    assert(chip.display[10 * 64 + 11] == 1);

    printf("Test no collision: OK\n");
}

void test_horizontal_wrapping(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.I = 0x300;
    chip.RAM[0x300] = 0xC0;

    chip.V[0] = 63;
    chip.V[1] = 10;

    chip8_op_Dxyn(&chip, 0, 1, 1);

    assert(chip.display[10 * 64 + 63] == 1);
    assert(chip.display[10 * 64] == 1);

    printf("Test horizontal wrapping: OK\n");
}

void test_vertical_wrapping(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.I = 0x300;
    chip.RAM[0x300] = 0x80;
    chip.RAM[0x301] = 0x40;

    chip.V[0] = 10;
    chip.V[1] = 31;

    chip8_op_Dxyn(&chip, 0, 1, 2);

    assert(chip.display[31 * 64 + 10] == 1);
    assert(chip.display[0 * 64 + 11] == 1);

    printf("Test vertical wrapping: OK\n");
}

int main(void) {
    test_draw_single_pixel();
    test_draw_multiple_pixels();
    test_collision();
    test_no_collision();
    test_horizontal_wrapping();
    test_vertical_wrapping();

    printf("\nAll DXYN tests passed!\n");

    return 0;
}
