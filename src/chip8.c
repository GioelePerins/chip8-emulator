
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#include "disassembler.h"
#include "chip8.h"

/* CHIP-8 font data: each hexadecimal digit is represented by a 5-byte sprite. */
static const uint8_t BASE_SPRITE = 0x050;
static const uint8_t chip8_font[80] = {
    // 0
    0xF0, 0x90, 0x90, 0x90, 0xF0,
    // 1
    0x20, 0x60, 0x20, 0x20, 0x70,
    // 2
    0xF0, 0x10, 0xF0, 0x80, 0xF0,
    // 3
    0xF0, 0x10, 0xF0, 0x10, 0xF0,
    // 4
    0x90, 0x90, 0xF0, 0x10, 0x10,
    // 5
    0xF0, 0x80, 0xF0, 0x10, 0xF0,
    // 6
    0xF0, 0x80, 0xF0, 0x90, 0xF0,
    // 7
    0xF0, 0x10, 0x20, 0x40, 0x40,
    // 8
    0xF0, 0x90, 0xF0, 0x90, 0xF0,
    // 9
    0xF0, 0x90, 0xF0, 0x10, 0xF0,
    // A
    0xF0, 0x90, 0xF0, 0x90, 0x90,
    // B
    0xE0, 0x90, 0xE0, 0x90, 0xE0,
    // C
    0xF0, 0x80, 0x80, 0x80, 0xF0,
    // D
    0xE0, 0x90, 0x90, 0x90, 0xE0,
    // E
    0xF0, 0x80, 0xF0, 0x80, 0xF0,
    // F
    0xF0, 0x80, 0xF0, 0x80, 0x80
};


/* ------------------------------- INITIALIZATION ------------------------------- */

void chip8_init(Chip8 *chip8) {

    for (size_t i = 0; i < sizeof(chip8->RAM); i++) {
        chip8->RAM[i] = 0x00;
    }

    for (size_t i = 0; i < sizeof(chip8->V); i++) {
        chip8->V[i] = 0x00;
    }

    for (size_t i = 0; i < sizeof(chip8->stack) / sizeof(chip8->stack[0]); i++) {
        chip8->stack[i] = 0x00;
    }

    for (size_t i = 0; i < sizeof(chip8->display); i++) {
        chip8->display[i] = 0x00;
    }

    for (size_t i = 0; i < sizeof(chip8->keys); i++) {
        chip8->keys[i] = 0;
    }

    chip8->I = 0x000;
    chip8->PC = 0x200;
    chip8->SP = 0x00;
    chip8->delay_timer = 0x00;
    chip8->sound_timer = 0x00;
    chip8->halted = false;

    // The font sprites are stored in the reserved lower memory area.
    memcpy(&chip8->RAM[BASE_SPRITE], chip8_font, sizeof(chip8_font));

    chip8->waiting_for_key = false;
    chip8->waiting_register = 0x0;
    chip8->waiting_for_key_release = false;
    chip8->pressed_key = 0x0;

    chip8->display_changed = true;
    chip8->trace_instructions = false;
    
}


/* ------------------------------- ROM LOADING ------------------------------- */

bool chip8_load_program(Chip8 *chip8, const uint8_t *data, size_t size) {

    // CHIP-8 programs start at 0x200; reject ROMs that exceed available memory.
    if (chip8 == NULL || data == NULL || size == 0 || size > sizeof(chip8->RAM) - 0x200) {
        return false;
    }

    memcpy(&chip8->RAM[0x200], data, size);
    chip8->PC = 0x200;

    return true;
}


/* ------------------------------- FETCH ------------------------------- */

uint16_t chip8_fetch(Chip8 *chip8) {

    if (chip8 == NULL || chip8->PC >= sizeof(chip8->RAM) - 1) {
        if (chip8 != NULL) {
            chip8->halted = true;
        }
        return 0;
    }

    // CHIP-8 instructions are 16 bits and stored in big-endian byte order.
    uint16_t opcode = ((uint16_t)chip8->RAM[chip8->PC] << 8) | chip8->RAM[chip8->PC + 1];

    chip8->PC += 2;

    return opcode;
}


/* ------------------------------- CONTROL FLOW ------------------------------- */

void chip8_op_00ee(Chip8 *chip8) {

    if (chip8->SP == 0)
        return;

    // Restore the return address from the top of the stack.
    chip8->SP--;
    chip8->PC = chip8->stack[chip8->SP];
    chip8->stack[chip8->SP] = 0;
}

void chip8_op_1nnn(Chip8 *chip8, uint16_t nnn) {
    chip8->PC = nnn;
}

void chip8_op_2nnn(Chip8 *chip8, uint16_t nnn) {

    if (chip8->SP >= sizeof(chip8->stack) / sizeof(chip8->stack[0]))
        return;

    // Save the address of the next instruction before jumping to the subroutine.
    chip8->stack[chip8->SP] = chip8->PC;
    chip8->SP++;
    chip8->PC = nnn;
}

void chip8_op_3xnn(Chip8 *chip8, uint8_t x, uint8_t nn) {
    if (chip8->V[x] == nn) {
        chip8->PC += 2;
    }
}

void chip8_op_4xnn(Chip8 *chip8, uint8_t x, uint8_t nn) {
    if (chip8->V[x] != nn) {
        chip8->PC += 2;
    }
}

void chip8_op_5xy0(Chip8 *chip8, uint8_t x, uint8_t y) {
    if (chip8->V[x] == chip8->V[y]) {
        chip8->PC += 2;
    }
}

void chip8_op_9xy0(Chip8 *chip8, uint8_t x, uint8_t y) {
    if (chip8->V[x] != chip8->V[y]) {
        chip8->PC += 2;
    }
}

void chip8_op_Bnnn(Chip8 *chip8, uint16_t nnn) {

    // The jump base register is configurable through the CHIP-8 quirk settings.
    uint8_t x = chip8->jump_uses_vx ? (nnn & 0xF00) >> 8 : 0;
    chip8->PC = chip8->V[x] + nnn;
}


/* ------------------------------- REGISTERS AND ARITHMETIC ------------------------------- */

void chip8_op_6xnn(Chip8 *chip8, uint8_t x, uint8_t nn) {
    chip8->V[x] = nn;
}

void chip8_op_7xnn(Chip8 *chip8, uint8_t x, uint8_t nn) {
    chip8->V[x] += nn;
}

void chip8_op_8xy0(Chip8 *chip8, uint8_t x, uint8_t y) {
    chip8->V[x] = chip8->V[y];
}

void chip8_op_8xy1(Chip8 *chip8, uint8_t x, uint8_t y) {
    uint8_t result = chip8->V[x] | chip8->V[y];
    chip8->V[x] = result;
    chip8->V[0xF] = 0;
}

void chip8_op_8xy2(Chip8 *chip8, uint8_t x, uint8_t y) {
    uint8_t result = chip8->V[x] & chip8->V[y];
    chip8->V[x] = result;
    chip8->V[0xF] = 0;
}

void chip8_op_8xy3(Chip8 *chip8, uint8_t x, uint8_t y) {
    uint8_t result = chip8->V[x] ^ chip8->V[y];
    chip8->V[x] = result;
    chip8->V[0xF] = 0;
}

void chip8_op_8xy4(Chip8 *chip8, uint8_t x, uint8_t y) {

    // Use a wider type to detect overflow before storing the 8-bit result.
    int temp = chip8->V[x] + chip8->V[y];
    uint8_t result = temp & 0xFF;
    uint8_t carry = temp > 255 ? 1 : 0;

    chip8->V[x] = result;
    chip8->V[15] = carry;
}

void chip8_op_8xy5(Chip8 *chip8, uint8_t x, uint8_t y) {

    int temp = chip8->V[x] - chip8->V[y];
    uint8_t result = temp & 0xFF;

    // VF is set when no borrow occurs.
    uint8_t borrow = temp < 0 ? 0 : 1;

    chip8->V[x] = result;
    chip8->V[15] = borrow;
}

void chip8_op_8xy6(Chip8 *chip8, uint8_t x, uint8_t y) {

    // Some CHIP-8 implementations shift Vy instead of Vx.
    uint8_t source = chip8->shift_uses_vy ? chip8->V[y] : chip8->V[x];

    uint8_t last_digit = source & 0x01;
    uint8_t result = source >> 1;

    chip8->V[x] = result;
    chip8->V[15] = last_digit;
}

void chip8_op_8xy7(Chip8 *chip8, uint8_t x, uint8_t y) {

    int temp = chip8->V[y] - chip8->V[x];
    uint8_t result = temp & 0xFF;

    // VF is set when no borrow occurs.
    uint8_t borrow = temp < 0 ? 0 : 1;

    chip8->V[x] = result;
    chip8->V[15] = borrow;
}

void chip8_op_8xyE(Chip8 *chip8, uint8_t x, uint8_t y) {

    // Some CHIP-8 implementations shift Vy instead of Vx.
    uint8_t source = chip8->shift_uses_vy ? chip8->V[y] : chip8->V[x];

    uint8_t last_digit = (source & 0x80) >> 7;
    uint8_t result = source << 1;

    chip8->V[x] = result;
    chip8->V[15] = last_digit;
}

void chip8_op_Cxnn(Chip8 *chip8, uint8_t x, uint8_t nn) {
    chip8->V[x] = (rand() % (256)) & nn;
}


/* ------------------------------- MEMORY OPERATIONS ------------------------------- */

void chip8_op_Annn(Chip8 *chip8, uint16_t nnn) {
    chip8->I = nnn;
}

void chip8_op_Fx1E(Chip8 *chip8, uint8_t x) {
    chip8->I += chip8->V[x];
}

void chip8_op_Fx29(Chip8 *chip8, uint8_t x) {

    // Each font character occupies five consecutive bytes.
    uint8_t digit = chip8->V[x] & 0x0F;
    chip8->I = BASE_SPRITE + (digit * 5);
}

void chip8_op_Fx33(Chip8 *chip8, uint8_t x) {

    // BCD conversion writes three bytes, so ensure the entire range is valid.
    if ((size_t)chip8->I + 2 >= sizeof(chip8->RAM)) {
        chip8->halted = true;
        return;
    }

    uint8_t num = chip8->V[x];

    // Store hundreds, tens and units in consecutive memory locations.
    for (uint8_t i = 3; i > 0; i--) {
        chip8->RAM[chip8->I + i - 1] = num % 10;
        num /= 10;
    }
}

void chip8_op_Fx55(Chip8 *chip8, uint8_t x) {

    // Check that all registers V0 through Vx fit in memory starting at I.
    if ((size_t)chip8->I + x + 1 > sizeof(chip8->RAM)) {
        chip8->halted = true;
        return;
    }

    for (uint8_t i = 0; i < x + 1; i++) {
        chip8->RAM[chip8->I + i] = chip8->V[i];
    }

    // Whether I is incremented after the operation depends on the selected quirk.
    if (chip8->load_store_increments_i) {
        chip8->I += x + 1;
    }
}

void chip8_op_Fx65(Chip8 *chip8, uint8_t x) {

    // Check that all requested memory locations are within RAM.
    if ((size_t)chip8->I + x + 1 > sizeof(chip8->RAM) || x > 15) {
        chip8->halted = true;
        return;
    }

    for (uint8_t i = 0; i < x + 1; i++) {
        chip8->V[i] = chip8->RAM[chip8->I + i];
    }

    if (chip8->load_store_increments_i) {
        chip8->I += x + 1;
    }
}


/* ------------------------------- GRAPHICS ------------------------------- */

void chip8_op_00E0(Chip8 *chip8) {

    memset(chip8->display, 0, sizeof(chip8->display));
    chip8->display_changed = true;
}

void chip8_op_Dxyn(Chip8 *chip8, uint8_t x, uint8_t y, uint8_t n) {

    // Each sprite row occupies one byte in memory.
    if ((size_t)chip8->I + n > sizeof(chip8->RAM)) {
        chip8->halted = true;
        return;
    }

    uint8_t sprite;
    uint8_t mask;
    uint8_t on;
    uint8_t x_screen = chip8->V[x] % 64;
    uint8_t y_screen = chip8->V[y] % 32;

    int index;

    // VF indicates whether drawing caused any previously set pixel to be erased.
    chip8->V[15] = 0;

    for (int i = 0; i < n; i++) {
        mask = 0x80;

        sprite = chip8->RAM[chip8->I + i];

        for (int j = 0; j < 8; mask = mask >> 1, j++) {
            on = (sprite & mask) != 0;

            int x_pixel = x_screen + j;
            int y_pixel = y_screen + i;

            // Apply either screen wrapping or clipping according to the configured quirk.
            if (chip8->sprite_wrapping) {
                index = (x_pixel % 64) + ((y_pixel % 32) * 64);
            } else if (x_pixel < 0 || x_pixel > 63 || y_pixel < 0 || y_pixel > 31) {
                continue;
            } else {
                index = x_pixel + y_pixel * 64;
            }

            if (chip8->display[index] == 1 && on == 1) {
                chip8->V[15] = 1;
            }

            uint8_t old_pixel = chip8->display[index];

            // Sprites are drawn using XOR, so overlapping set pixels are erased.
            chip8->display[index] = chip8->display[index] ^ on;

            if (!chip8->display_changed && chip8->display[index] != old_pixel) {
                chip8->display_changed = true;
            }
        }
    }
}


/* ------------------------------- INPUT ------------------------------- */

void chip8_op_Ex9e(Chip8 *chip8, uint8_t x) {

    uint8_t key = chip8->V[x];

    if (key > 0x0F) {
        return;
    }

    if (chip8->keys[key]) {
        chip8->PC += 2;
    }
}

void chip8_op_ExA1(Chip8 *chip8, uint8_t x) {

    uint8_t key = chip8->V[x];

    if (key > 0x0F) {
        return;
    }

    if (!chip8->keys[key]) {
        chip8->PC += 2;
    }
}

void chip8_op_Fx0A(Chip8 *chip8, uint8_t x) {

    // Execution pauses until a key press is received.
    chip8->waiting_for_key_release = false;
    chip8->waiting_for_key = true;
    chip8->waiting_register = x;
}

void chip8_key_press(Chip8 *chip8, uint8_t key) {

    if (key > 0x0F) {
        return;
    }

    chip8->keys[key] = 1;

    if (!chip8->waiting_for_key) {
        return;
    }

    // Store the pressed key in the register requested by FX0A.
    chip8->V[chip8->waiting_register] = key;
    chip8->waiting_for_key = false;

    // Optionally keep the CPU waiting until the pressed key is released.
    if (chip8->fx0a_wait_for_release) {
        chip8->pressed_key = key;
        chip8->waiting_for_key_release = true;
    }
}

void chip8_key_release(Chip8 *chip8, uint8_t key) {

    if (key > 0x0F) {
        return;
    }

    chip8->keys[key] = 0;

    // Resume execution only when the key associated with FX0A is released.
    if (chip8->waiting_for_key_release && key == chip8->pressed_key) {
        chip8->waiting_for_key_release = false;
    }
}


/* ------------------------------- TIMERS AND AUDIO ------------------------------- */

void chip8_op_Fx07(Chip8 *chip8, uint8_t x) {
    chip8->V[x] = chip8->delay_timer;
}

void chip8_op_Fx15(Chip8 *chip8, uint8_t x) {
    chip8->delay_timer = chip8->V[x];
}

void chip8_op_Fx18(Chip8 *chip8, uint8_t x) {
    chip8->sound_timer = chip8->V[x];
}

void chip8_update_timers(Chip8 *chip8) {

    // CHIP-8 timers count down at the configured timer frequency.
    if (chip8->delay_timer > 0) {
        chip8->delay_timer--;
    }

    if (chip8->sound_timer > 0) {
        chip8->sound_timer--;
    }
}

bool chip8_is_sound_active(const Chip8 *chip8) {
    return chip8->sound_timer > 0;
}


/* ------------------------------- INSTRUCTION DECODING ------------------------------- */

bool chip8_decode(Chip8 *chip8, uint16_t opcode) {

    uint8_t type = (opcode & 0xF000) >> 12;

    switch (type) {

        case 0x0: {
            if (opcode == 0x00EE) {
                chip8_op_00ee(chip8);
            }
            else if (opcode == 0x00E0) {
                chip8_op_00E0(chip8);
            }

            // Other 0NNN instructions are treated as SYS and ignored.
            return true;
        }

        case 0x1: {
            uint16_t nnn = (opcode & 0x0FFF);
            chip8_op_1nnn(chip8, nnn);
            return true;
        }

        case 0x2: {
            uint16_t nnn = (opcode & 0x0FFF);
            chip8_op_2nnn(chip8, nnn);
            return true;
        }

        case 0x3: {
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t nn = (opcode & 0x00FF);
            chip8_op_3xnn(chip8, x, nn);
            return true;
        }

        case 0x4: {
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t nn = (opcode & 0x00FF);
            chip8_op_4xnn(chip8, x, nn);
            return true;
        }

        case 0x5: {
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t y = (opcode & 0x00F0) >> 4;
            uint8_t last_nibble = (opcode & 0x000F);

            // Only 5XY0 is a valid CHIP-8 instruction in this opcode family.
            if (last_nibble != 0) return false;

            chip8_op_5xy0(chip8, x, y);
            return true;
        }

        case 0x6: {
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t nn = (opcode & 0x00FF);
            chip8_op_6xnn(chip8, x, nn);
            return true;
        }

        case 0x7: {
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t nn = (opcode & 0x00FF);
            chip8_op_7xnn(chip8, x, nn);
            return true;
        }

        case 0x8: {
            uint8_t operation = (opcode & 0x000F);
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t y = (opcode & 0x00F0) >> 4;

            // The lowest nibble selects the arithmetic or bitwise operation.
            switch (operation) {
                case 0x0:
                    chip8_op_8xy0(chip8, x, y);
                    return true;

                case 0x1:
                    chip8_op_8xy1(chip8, x, y);
                    return true;

                case 0x2:
                    chip8_op_8xy2(chip8, x, y);
                    return true;

                case 0x3:
                    chip8_op_8xy3(chip8, x, y);
                    return true;

                case 0x4:
                    chip8_op_8xy4(chip8, x, y);
                    return true;

                case 0x5:
                    chip8_op_8xy5(chip8, x, y);
                    return true;

                case 0x6:
                    chip8_op_8xy6(chip8, x, y);
                    return true;

                case 0x7:
                    chip8_op_8xy7(chip8, x, y);
                    return true;

                case 0xE:
                    chip8_op_8xyE(chip8, x, y);
                    return true;

                default:
                    return false;
            }
        }

        case 0x9: {
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t y = (opcode & 0x00F0) >> 4;
            uint8_t last_nibble = (opcode & 0x000F);

            if (last_nibble != 0) return false;

            chip8_op_9xy0(chip8, x, y);
            return true;
        }

        case 0xA: {
            uint16_t nnn = (opcode & 0x0FFF);
            chip8_op_Annn(chip8, nnn);
            return true;
        }

        case 0xB: {
            uint16_t nnn = (opcode & 0x0FFF);
            chip8_op_Bnnn(chip8, nnn);
            return true;
        }

        case 0xC: {
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t nn = (opcode & 0x00FF);
            chip8_op_Cxnn(chip8, x, nn);
            return true;
        }

        case 0xD: {
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t y = (opcode & 0x00F0) >> 4;
            uint8_t n = (opcode & 0x000F);

            chip8_op_Dxyn(chip8, x, y, n);

            return true;
        }

        case 0xE: {
            uint8_t operation = (opcode & 0x00FF);
            uint8_t x = (opcode & 0x0F00) >> 8;

            if (operation == 0x9E) {
                chip8_op_Ex9e(chip8, x);
                return true;
            }

            if (operation == 0xA1) {
                chip8_op_ExA1(chip8, x);
                return true;
            }

            return false;
        }

        case 0xF: {
            uint8_t operation = (opcode & 0x00FF);
            uint8_t x = (opcode & 0x0F00) >> 8;

            // Dispatch the remaining instructions according to their low byte.
            switch (operation) {

                case 0x07: {
                    chip8_op_Fx07(chip8, x);
                    return true;
                }

                case 0x0A: {
                    chip8_op_Fx0A(chip8, x);
                    return true;
                }

                case 0x15: {
                    chip8_op_Fx15(chip8, x);
                    return true;
                }

                case 0x18: {
                    chip8_op_Fx18(chip8, x);
                    return true;
                }

                case 0x1E: {
                    chip8_op_Fx1E(chip8, x);
                    return true;
                }

                case 0x29: {
                    chip8_op_Fx29(chip8, x);
                    return true;
                }

                case 0x33: {
                    chip8_op_Fx33(chip8, x);
                    return true;
                }

                case 0x55: {
                    chip8_op_Fx55(chip8, x);
                    return true;
                }

                case 0x65: {
                    chip8_op_Fx65(chip8, x);
                    return true;
                }

                default:
                    return false;
            }
        }

        default:
            return false;
    }
}


/* ------------------------------- CPU CYCLE ------------------------------- */

void chip8_cycle(Chip8 *chip8) {

    // Do not execute instructions while halted or waiting for the required key event.
    if (chip8->halted || chip8->waiting_for_key || chip8->waiting_for_key_release) {
        return;
    }

    uint16_t opcode = chip8_fetch(chip8);

    if (chip8->halted) {
        return;
    }

    // Optional instruction tracing prints the address, opcode and disassembled form.
    if (chip8->trace_instructions) {
        char instruction[64];

        if (chip8_disassemble(opcode, instruction, sizeof(instruction))) {
            printf("PC: %03X | OPCODE: %04X | %s\n",
                chip8->PC - 2,
                opcode,
                instruction);
        }
    }

    // An unsupported opcode stops the emulation.
    if (!chip8_decode(chip8, opcode)) {
        chip8->halted = true;
    }
}
