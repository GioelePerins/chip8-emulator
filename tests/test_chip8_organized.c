#include <stdio.h>
#include <assert.h>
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
}

void test_Ex9e_key_pressed(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.PC = 0x300;
    chip.V[0] = 0xA;
    chip.keys[0xA] = 1;

    chip8_op_Ex9e(&chip, 0);

    assert(chip.PC == 0x302);
}

void test_Ex9e_key_not_pressed(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.PC = 0x300;
    chip.V[0] = 0xA;
    chip.keys[0xA] = 0;

    chip8_op_Ex9e(&chip, 0);

    assert(chip.PC == 0x300);
}

void test_Ex9e_invalid_key(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.PC = 0x300;
    chip.V[0] = 0x10;

    chip8_op_Ex9e(&chip, 0);

    assert(chip.PC == 0x300);
    assert(chip.halted == false);
}

void test_Exa1_key_not_pressed(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.PC = 0x300;
    chip.V[0] = 0x5;
    chip.keys[0x5] = 0;

    chip8_op_ExA1(&chip, 0);

    assert(chip.PC == 0x302);
}

void test_Exa1_key_pressed(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.PC = 0x300;
    chip.V[0] = 0x5;
    chip.keys[0x5] = 1;

    chip8_op_ExA1(&chip, 0);

    assert(chip.PC == 0x300);
}

void test_Exa1_invalid_key(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.PC = 0x300;
    chip.V[0] = 0x10;

    chip8_op_ExA1(&chip, 0);

    assert(chip.PC == 0x300);
    assert(chip.halted == false);
}

void test_Fx0A_wait_state(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip8_op_Fx0A(&chip, 2);

    assert(chip.waiting_for_key == true);
    assert(chip.waiting_register == 2);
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
}

void test_key_press_while_waiting(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip8_op_Fx0A(&chip, 3);

    chip8_key_press(&chip, 0xA);

    assert(chip.V[3] == 0xA);
    assert(chip.keys[0xA] == 1);
    assert(chip.waiting_for_key == false);
}

void test_key_press_without_waiting(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.V[3] = 0x55;

    chip8_key_press(&chip, 0x5);

    assert(chip.keys[0x5] == 1);
    assert(chip.V[3] == 0x55);
    assert(chip.waiting_for_key == false);
}

void test_key_release(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip8_key_press(&chip, 0x5);
    chip8_key_release(&chip, 0x5);

    assert(chip.keys[0x5] == 0);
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
}

void test_timers_decrement(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.delay_timer = 10;
    chip.sound_timer = 5;

    chip8_update_timers(&chip);

    assert(chip.delay_timer == 9);
    assert(chip.sound_timer == 4);
}

void test_delay_timer_zero(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.delay_timer = 0;
    chip.sound_timer = 5;

    chip8_update_timers(&chip);

    assert(chip.delay_timer == 0);
    assert(chip.sound_timer == 4);
}

void test_sound_timer_zero(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.delay_timer = 5;
    chip.sound_timer = 0;

    chip8_update_timers(&chip);

    assert(chip.delay_timer == 4);
    assert(chip.sound_timer == 0);
}

void test_both_timers_zero(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.delay_timer = 0;
    chip.sound_timer = 0;

    chip8_update_timers(&chip);

    assert(chip.delay_timer == 0);
    assert(chip.sound_timer == 0);
}

void test_Fx07(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.delay_timer = 120;

    chip8_op_Fx07(&chip, 3);

    assert(chip.V[3] == 120);
    assert(chip.delay_timer == 120);
}

void test_Fx15(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.V[4] = 100;

    chip8_op_Fx15(&chip, 4);

    assert(chip.delay_timer == 100);
    assert(chip.V[4] == 100);
}

void test_Fx18(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.V[5] = 60;

    chip8_op_Fx18(&chip, 5);

    assert(chip.sound_timer == 60);
    assert(chip.V[5] == 60);
}

void test_sound_active(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.sound_timer = 1;

    assert(chip8_is_sound_active(&chip) == true);
}

void test_sound_inactive(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.sound_timer = 0;

    assert(chip8_is_sound_active(&chip) == false);
}

void test_decode_valid_opcode(void) {
    Chip8 chip;
    chip8_init(&chip);

    bool result = chip8_decode(&chip, 0x60AB);

    assert(result == true);
    assert(chip.V[0] == 0xAB);
}

void test_decode_invalid_opcode(void) {
    Chip8 chip;
    chip8_init(&chip);

    bool result = chip8_decode(&chip, 0x8128);

    assert(result == false);
}

void test_decode_sys_opcode(void) {
    Chip8 chip;
    chip8_init(&chip);

    bool result = chip8_decode(&chip, 0x0123);

    assert(result == true);
    assert(chip.halted == false);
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
}

void test_cycle_invalid_opcode(void) {
    Chip8 chip;
    chip8_init(&chip);

    chip.RAM[0x200] = 0x81;
    chip.RAM[0x201] = 0x28;

    chip8_cycle(&chip);

    assert(chip.halted == true);
    assert(chip.PC == 0x202);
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

void test_8xy1_resets_vf(void) {
    Chip8 chip8;
    chip8_init(&chip8);

    chip8.V[0] = 0x0F;
    chip8.V[1] = 0xF0;
    chip8.V[0xF] = 0xAA;

    chip8_op_8xy1(&chip8, 0, 1);

    assert(chip8.V[0] == 0xFF);
    assert(chip8.V[0xF] == 0);
}

void test_8xy2_resets_vf(void) {
    Chip8 chip8;
    chip8_init(&chip8);

    chip8.V[0] = 0x0F;
    chip8.V[1] = 0xF0;
    chip8.V[0xF] = 0xAA;

    chip8_op_8xy2(&chip8, 0, 1);

    assert(chip8.V[0] == 0x00);
    assert(chip8.V[0xF] == 0);
}

void test_8xy3_resets_vf(void) {
    Chip8 chip8;
    chip8_init(&chip8);

    chip8.V[0] = 0xFF;
    chip8.V[1] = 0x0F;
    chip8.V[0xF] = 0xAA;

    chip8_op_8xy3(&chip8, 0, 1);

    assert(chip8.V[0] == 0xF0);
    assert(chip8.V[0xF] == 0);
}

void test_Dxyn_clip_right_edge(void) {
    Chip8 chip8;
    chip8_init(&chip8);

    chip8.sprite_wrapping = false;
    chip8.I = 0x300;
    chip8.V[0] = 63;
    chip8.V[1] = 10;

    chip8.RAM[0x300] = 0xC0; // 11000000

    chip8_op_Dxyn(&chip8, 0, 1, 1);

    assert(chip8.display[10 * 64 + 63] == 1);
    assert(chip8.display[10 * 64 + 0] == 0);
    assert(chip8.halted == false);
}

void test_Dxyn_clip_bottom_edge(void) {
    Chip8 chip8;
    chip8_init(&chip8);

    chip8.sprite_wrapping = false;
    chip8.I = 0x300;
    chip8.V[0] = 10;
    chip8.V[1] = 31;

    chip8.RAM[0x300] = 0x80;
    chip8.RAM[0x301] = 0x80;

    chip8_op_Dxyn(&chip8, 0, 1, 2);

    assert(chip8.display[31 * 64 + 10] == 1);
    assert(chip8.display[0 * 64 + 10] == 0);
    assert(chip8.halted == false);
}

void test_Dxyn_clip_collision(void) {
    Chip8 chip8;
    chip8_init(&chip8);

    chip8.sprite_wrapping = false;
    chip8.I = 0x300;
    chip8.V[0] = 63;
    chip8.V[1] = 10;

    chip8.RAM[0x300] = 0xC0;

    // First draw
    chip8_op_Dxyn(&chip8, 0, 1, 1);

    // Second draw: collision on the visible pixel
    chip8_op_Dxyn(&chip8, 0, 1, 1);

    assert(chip8.display[10 * 64 + 63] == 0);
    assert(chip8.display[10 * 64 + 0] == 0);
    assert(chip8.V[0xF] == 1);
    assert(chip8.halted == false);
}
/*
 * CHIP-8 unit tests
 *
 * Each test is executed through RUN_TEST, which prints a colored result.
 * ANSI colors are supported by modern Windows Terminal and PowerShell.
 */

#define COLOR_RESET "\x1b[0m"
#define COLOR_GREEN "\x1b[32m"
#define COLOR_CYAN  "\x1b[36m"
#define COLOR_BOLD  "\x1b[1m"

static unsigned int tests_run = 0;

#define RUN_TEST(test_function)                 \
    do {                                        \
        test_function();                       \
        tests_run++;                            \
        printf("  " COLOR_GREEN "[PASS]"       \
               COLOR_RESET " %s\n",             \
               #test_function);                \
    } while (0)

#define TEST_SECTION(title)                     \
    printf("\n" COLOR_BOLD COLOR_CYAN           \
           title COLOR_RESET "\n")

int main(void) {
    printf(COLOR_BOLD "CHIP-8 TEST SUITE" COLOR_RESET "\n");

    TEST_SECTION("Display instructions (DXYN)");
    RUN_TEST(test_draw_single_pixel);
    RUN_TEST(test_draw_multiple_pixels);
    RUN_TEST(test_collision);
    RUN_TEST(test_no_collision);
    RUN_TEST(test_horizontal_wrapping);
    RUN_TEST(test_vertical_wrapping);
    RUN_TEST(test_Dxyn_wrap_right_edge);
    RUN_TEST(test_Dxyn_wrap_bottom_edge);

    TEST_SECTION("Key skip instructions (EX9E / EXA1)");
    RUN_TEST(test_Ex9e_key_pressed);
    RUN_TEST(test_Ex9e_key_not_pressed);
    RUN_TEST(test_Ex9e_invalid_key);
    RUN_TEST(test_Exa1_key_not_pressed);
    RUN_TEST(test_Exa1_key_pressed);
    RUN_TEST(test_Exa1_invalid_key);

    TEST_SECTION("Keyboard input and FX0A");
    RUN_TEST(test_Fx0A_wait_state);
    RUN_TEST(test_cycle_while_waiting);
    RUN_TEST(test_key_press_while_waiting);
    RUN_TEST(test_key_press_without_waiting);
    RUN_TEST(test_key_release);
    RUN_TEST(test_invalid_key);

    TEST_SECTION("Timer updates");
    RUN_TEST(test_timers_decrement);
    RUN_TEST(test_delay_timer_zero);
    RUN_TEST(test_sound_timer_zero);
    RUN_TEST(test_both_timers_zero);

    TEST_SECTION("Timer instructions");
    RUN_TEST(test_Fx07);
    RUN_TEST(test_Fx15);
    RUN_TEST(test_Fx18);

    TEST_SECTION("Sound timer state");
    RUN_TEST(test_sound_active);
    RUN_TEST(test_sound_inactive);

    TEST_SECTION("Opcode decoding");
    RUN_TEST(test_decode_valid_opcode);
    RUN_TEST(test_decode_invalid_opcode);
    RUN_TEST(test_decode_sys_opcode);
    RUN_TEST(test_8xy1_resets_vf);
    RUN_TEST(test_8xy2_resets_vf);
    RUN_TEST(test_8xy3_resets_vf);
    RUN_TEST(test_Dxyn_clip_right_edge);
    RUN_TEST(test_Dxyn_clip_bottom_edge);
    RUN_TEST(test_Dxyn_clip_collision);

    TEST_SECTION("CPU cycle");
    RUN_TEST(test_cycle_valid_opcode);
    RUN_TEST(test_cycle_invalid_opcode);
    RUN_TEST(test_cycle_stops_when_halted);

    printf("\n" COLOR_BOLD COLOR_GREEN
           "All %u tests passed." COLOR_RESET "\n\n", tests_run);

    return 0;
}
