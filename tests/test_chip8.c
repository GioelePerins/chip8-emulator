#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <time.h>
#include "../src/chip8.h"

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

void test_Ex9e_key_pressed(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.PC = 0x300;
    chip.V[0] = 0xA;
    chip.keys[0xA] = 1;

    chip8_op_Ex9e(&chip, 0);

    assert(chip.PC == 0x302);
    printf("Test EX9E key pressed: OK\n");
}

void test_Ex9e_key_not_pressed(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.PC = 0x300;
    chip.V[0] = 0xA;
    chip.keys[0xA] = 0;

    chip8_op_Ex9e(&chip, 0);

    assert(chip.PC == 0x300);
    printf("Test EX9E key not pressed: OK\n");
}

void test_Ex9e_invalid_key(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.PC = 0x300;
    chip.V[0] = 0x10;

    chip8_op_Ex9e(&chip, 0);

    assert(chip.PC == 0x300);
    assert(chip.halted == false);

    printf("Test EX9E invalid key: OK\n");
}

void test_Exa1_key_not_pressed(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.PC = 0x300;
    chip.V[0] = 0x5;
    chip.keys[0x5] = 0;

    chip8_op_ExA1(&chip, 0);

    assert(chip.PC == 0x302);
    printf("Test EXA1 key not pressed: OK\n");
}

void test_Exa1_key_pressed(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.PC = 0x300;
    chip.V[0] = 0x5;
    chip.keys[0x5] = 1;

    chip8_op_ExA1(&chip, 0);

    assert(chip.PC == 0x300);
    printf("Test EXA1 key pressed: OK\n");
}

void test_Exa1_invalid_key(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.PC = 0x300;
    chip.V[0] = 0x10;

    chip8_op_ExA1(&chip, 0);

    assert(chip.PC == 0x300);
    assert(chip.halted == false);

    printf("Test EXA1 invalid key: OK\n");
}

void test_Fx0A_wait_state(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip8_op_Fx0A(&chip, 2);

    assert(chip.waiting_for_key == true);
    assert(chip.waiting_register == 2);

    printf("Test FX0A wait state: OK\n");
}

void test_cycle_while_waiting(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.PC = 0x300;
    chip.waiting_for_key = true;

    chip.RAM[0x300] = 0x60; // 600A: V0 = 0x0A
    chip.RAM[0x301] = 0x0A;

    chip8_cycle(&chip);

    assert(chip.PC == 0x300);
    assert(chip.V[0] == 0);

    printf("Test cycle while waiting: OK\n");
}

void test_key_press_while_waiting(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip8_op_Fx0A(&chip, 3);

    chip8_key_press(&chip, 0xA);

    assert(chip.V[3] == 0xA);
    assert(chip.keys[0xA] == 1);
    assert(chip.waiting_for_key == false);



    printf("Test key press while waiting: OK\n");
}

void test_key_press_without_waiting(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.V[3] = 0x55;

    chip8_key_press(&chip, 0x5);

    assert(chip.keys[0x5] == 1);
    assert(chip.V[3] == 0x55);
    assert(chip.waiting_for_key == false);


    printf("Test key press without waiting: OK\n");
}

void test_key_release(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip8_key_press(&chip, 0x5);
    chip8_key_release(&chip, 0x5);

    assert(chip.keys[0x5] == 0);

    printf("Test key release: OK\n");
}

void test_invalid_key(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip8_key_press(&chip, 0x10);
    chip8_key_release(&chip, 0x10);

    assert(chip.waiting_for_key == false);

    for (int i = 0; i < 16; i++) {
        assert(chip.keys[i] == 0);
    }

    printf("Test invalid key: OK\n");
}

void test_timers_decrement(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.delay_timer = 10;
    chip.sound_timer = 5;

    chip8_update_timers(&chip);

    assert(chip.delay_timer == 9);
    assert(chip.sound_timer == 4);

    printf("Test timers decrement: OK\n");
}

void test_delay_timer_zero(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.delay_timer = 0;
    chip.sound_timer = 5;

    chip8_update_timers(&chip);

    assert(chip.delay_timer == 0);
    assert(chip.sound_timer == 4);

    printf("Test delay timer zero: OK\n");
}

void test_sound_timer_zero(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.delay_timer = 5;
    chip.sound_timer = 0;

    chip8_update_timers(&chip);

    assert(chip.delay_timer == 4);
    assert(chip.sound_timer == 0);

    printf("Test sound timer zero: OK\n");
}

void test_both_timers_zero(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.delay_timer = 0;
    chip.sound_timer = 0;

    chip8_update_timers(&chip);

    assert(chip.delay_timer == 0);
    assert(chip.sound_timer == 0);

    printf("Test both timers zero: OK\n");
}

void test_Fx07(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.delay_timer = 120;

    chip8_op_Fx07(&chip, 3);

    assert(chip.V[3] == 120);
    assert(chip.delay_timer == 120);

    printf("Test FX07: OK\n");
}

void test_Fx15(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.V[4] = 100;

    chip8_op_Fx15(&chip, 4);

    assert(chip.delay_timer == 100);
    assert(chip.V[4] == 100);

    printf("Test FX15: OK\n");
}

void test_Fx18(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.V[5] = 60;

    chip8_op_Fx18(&chip, 5);

    assert(chip.sound_timer == 60);
    assert(chip.V[5] == 60);

    printf("Test FX18: OK\n");
}

void test_sound_active(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.sound_timer = 1;

    assert(chip8_is_sound_active(&chip) == true);

    printf("Test sound active: OK\n");
}

void test_sound_inactive(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.sound_timer = 0;

    assert(chip8_is_sound_active(&chip) == false);

    printf("Test sound inactive: OK\n");
}

void test_decode_valid_opcode(void) {
    Chip8 chip;
    chip8_init(&chip);

    bool result = chip8_decode(&chip, 0x60AB);

    assert(result == true);
    assert(chip.V[0] == 0xAB);

    printf("Test decode valid opcode: OK\n");
}

void test_decode_invalid_opcode(void) {
    Chip8 chip;
    chip8_init(&chip);

    bool result = chip8_decode(&chip, 0x8128);

    assert(result == false);

    printf("Test decode invalid opcode: OK\n");
}

void test_decode_sys_opcode(void) {
    Chip8 chip;
    chip8_init(&chip);

    bool result = chip8_decode(&chip, 0x0123);

    assert(result == true);
    assert(chip.halted == false);

    printf("Test decode SYS opcode: OK\n");
}

void test_cycle_valid_opcode(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.RAM[0x200] = 0x60;
    chip.RAM[0x201] = 0xAB;

    chip8_cycle(&chip);

    assert(chip.V[0] == 0xAB);
    assert(chip.PC == 0x202);
    assert(chip.halted == false);

    printf("Test cycle valid opcode: OK\n");
}

void test_cycle_invalid_opcode(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.RAM[0x200] = 0x81;
    chip.RAM[0x201] = 0x28;

    chip8_cycle(&chip);

    assert(chip.halted == true);
    assert(chip.PC == 0x202);

    printf("Test cycle invalid opcode: OK\n");
}

void test_cycle_stops_when_halted(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.RAM[0x200] = 0x81;
    chip.RAM[0x201] = 0x28;

    chip8_cycle(&chip);

    uint16_t pc = chip.PC;

    chip8_cycle(&chip);

    assert(chip.PC == pc);
    assert(chip.halted == true);

    printf("Test cycle stops when halted: OK\n");
}

/**
 * @brief Tests sprite wrapping at the right screen edge.
 */
void test_Dxyn_wrap_right_edge(void) {
    Chip8 chip8;
    chip8_init(&chip8);

    chip8.I = 0x300;
    chip8.V[0] = 63;
    chip8.V[1] = 10;

    chip8.RAM[0x300] = 0xC0; // 11000000

    chip8_op_Dxyn(&chip8, 0, 1, 1);

    assert(chip8.display[10 * 64 + 63] == 1);
    assert(chip8.display[10 * 64 + 0] == 1);
    assert(chip8.halted == false);
}

/**
 * @brief Tests sprite wrapping at the bottom screen edge.
 */
void test_Dxyn_wrap_bottom_edge(void) {
    Chip8 chip8;
    chip8_init(&chip8);

    chip8.I = 0x300;
    chip8.V[0] = 10;
    chip8.V[1] = 31;

    chip8.RAM[0x300] = 0x80; // 10000000
    chip8.RAM[0x301] = 0x80; // 10000000

    chip8_op_Dxyn(&chip8, 0, 1, 2);

    assert(chip8.display[31 * 64 + 10] == 1);
    assert(chip8.display[0 * 64 + 10] == 1);
    assert(chip8.halted == false);
}

int main(void) {

    srand(time(NULL));

    test_draw_single_pixel();
    test_draw_multiple_pixels();
    test_collision();
    test_no_collision();
    test_horizontal_wrapping();
    test_vertical_wrapping();

    printf("\nAll DXYN tests passed!\n\n");

    test_Ex9e_key_pressed();
    test_Ex9e_key_not_pressed();
    test_Ex9e_invalid_key();

    test_Exa1_key_not_pressed();
    test_Exa1_key_pressed();
    test_Exa1_invalid_key();

    printf("\nAll input instruction tests passed!\n\n");

    test_Fx0A_wait_state();
    test_cycle_while_waiting();
    test_key_press_while_waiting();
    test_key_press_without_waiting();
    test_key_release();
    test_invalid_key();

    printf("\nAll input tests passed!\n\n");

    test_timers_decrement();
    test_delay_timer_zero();
    test_sound_timer_zero();
    test_both_timers_zero();

    printf("\nAll timer tests passed!\n\n");

    test_Fx07();
    test_Fx15();
    test_Fx18();

    printf("\nAll timer instruction tests passed!\n\n");

    test_sound_active();
    test_sound_inactive();

    test_decode_valid_opcode();
    test_decode_invalid_opcode();
    test_decode_sys_opcode();

    test_cycle_valid_opcode();
    test_cycle_invalid_opcode();
    test_cycle_stops_when_halted();

    return 0;
}
