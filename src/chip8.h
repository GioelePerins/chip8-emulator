#ifndef CHIP8_H
#define CHIP8_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Represents the complete state of a CHIP-8 virtual machine.
 */
typedef struct {
    /* Memory and registers */
    uint8_t RAM[4096];          /**< 4 KB of memory. */
    uint8_t V[16];              /**< General-purpose registers V0-VF. */
    uint16_t I;                 /**< Index register. */
    uint16_t PC;                /**< Program counter. */
    uint16_t stack[16];         /**< Subroutine return address stack. */
    uint8_t SP;                 /**< Stack pointer. */

    /* Display and input */
    uint8_t display[64 * 32];   /**< 64x32 monochrome framebuffer (0 = off, 1 = on). */
    uint8_t keys[16];           /**< CHIP-8 hexadecimal keypad state (0 = released, 1 = pressed). */

    /* Timers */
    uint8_t delay_timer;        /**< Delay timer, decremented at the configured timer frequency. */
    uint8_t sound_timer;        /**< Sound timer, active while its value is greater than zero. */

    /* Execution state */
    uint8_t waiting_register;   /**< V register used by the currently waiting FX0A instruction. */
    bool waiting_for_key;      /**< Indicates whether execution is waiting for a key press. */
    bool waiting_for_key_release; /**< Indicates whether execution is waiting for the pressed key to be released. */
    uint8_t pressed_key;        /**< Key captured by FX0A while waiting for its release. */
    bool halted;                /**< Indicates whether CPU execution has stopped. */

    /* Display state */
    bool display_changed;      /**< Indicates whether the framebuffer has been modified. */

    /* Compatibility quirks */
    bool shift_uses_vy;            /**< Use VY instead of VX as the source for shift instructions. */
    bool load_store_increments_i;  /**< Increment I after FX55 and FX65. */
    bool jump_uses_vx;             /**< Use VX instead of V0 for the BNNN jump instruction. */
    bool sprite_wrapping;           /**< Enable sprite wrapping at display boundaries instead of clipping. */
    bool fx0a_wait_for_release;     /**< Require key release before completing FX0A. */

    /* Debugging */
    bool trace_instructions;   /**< Enable instruction execution tracing. */

} Chip8;

/* Initialization and program loading */

/**
 * @brief Initializes a CHIP-8 machine with its default state.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 */
void chip8_init(Chip8 *chip8);

/**
 * @brief Loads a program into CHIP-8 memory starting at address 0x200.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param data Pointer to the program data.
 * @param size Size of the program in bytes.
 * @return true if the program was loaded successfully, false otherwise.
 */
bool chip8_load_program(Chip8 *chip8, const uint8_t *data, size_t size);

/* Instruction fetch and execution */

/**
 * @brief Fetches the next 16-bit instruction and advances the program counter.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @return The fetched opcode.
 */
uint16_t chip8_fetch(Chip8 *chip8);

/**
 * @brief Decodes and executes a CHIP-8 instruction.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param opcode Instruction to decode and execute.
 * @return true if the instruction is valid, false otherwise.
 */
bool chip8_decode(Chip8 *chip8, uint16_t opcode);

/**
 * @brief Executes one CPU cycle, including instruction fetching and decoding.
 *
 * Handles execution states such as halted execution and key waiting.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 */
void chip8_cycle(Chip8 *chip8);

/* Control flow instructions */

/**
 * @brief Returns from a subroutine using the address stored on the stack.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 */
void chip8_op_00ee(Chip8 *chip8);

/**
 * @brief Jumps to address NNN.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param nnn Target address.
 */
void chip8_op_1nnn(Chip8 *chip8, uint16_t nnn);

/**
 * @brief Calls a subroutine at address NNN, pushing the return address onto the stack.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param nnn Address of the called subroutine.
 */
void chip8_op_2nnn(Chip8 *chip8, uint16_t nnn);

/**
 * @brief Skips the next instruction if VX equals NN.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the source register.
 * @param nn Immediate 8-bit value.
 */
void chip8_op_3xnn(Chip8 *chip8, uint8_t x, uint8_t nn);

/**
 * @brief Skips the next instruction if VX does not equal NN.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the source register.
 * @param nn Immediate 8-bit value.
 */
void chip8_op_4xnn(Chip8 *chip8, uint8_t x, uint8_t nn);

/**
 * @brief Skips the next instruction if VX equals VY.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the first register.
 * @param y Index of the second register.
 */
void chip8_op_5xy0(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief Skips the next instruction if VX does not equal VY.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the first register.
 * @param y Index of the second register.
 */
void chip8_op_9xy0(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief Jumps to address NNN plus V0 or VX, depending on the configured quirk.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param nnn Base jump address.
 */
void chip8_op_Bnnn(Chip8 *chip8, uint16_t nnn);

/* Register and arithmetic instructions */

/**
 * @brief Sets VX to NN.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the destination register.
 * @param nn Immediate 8-bit value.
 */
void chip8_op_6xnn(Chip8 *chip8, uint8_t x, uint8_t nn);

/**
 * @brief Adds NN to VX.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the destination register.
 * @param nn Immediate 8-bit value.
 */
void chip8_op_7xnn(Chip8 *chip8, uint8_t x, uint8_t nn);

/**
 * @brief Sets VX to the value of VY.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the destination register.
 * @param y Index of the source register.
 */
void chip8_op_8xy0(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief Sets VX to the bitwise OR of VX and VY.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the destination register.
 * @param y Index of the source register.
 */
void chip8_op_8xy1(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief Sets VX to the bitwise AND of VX and VY.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the destination register.
 * @param y Index of the source register.
 */
void chip8_op_8xy2(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief Sets VX to the bitwise XOR of VX and VY.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the destination register.
 * @param y Index of the source register.
 */
void chip8_op_8xy3(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief Adds VY to VX and stores the carry flag in VF.
 *
 * VF is set to 1 if a carry occurs, otherwise 0.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the destination register.
 * @param y Index of the source register.
 */
void chip8_op_8xy4(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief Subtracts VY from VX and stores the no-borrow flag in VF.
 *
 * VF is set to 1 if no borrow occurs, otherwise 0.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the destination register.
 * @param y Index of the source register.
 */
void chip8_op_8xy5(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief Shifts VX one bit to the right and stores the least significant bit in VF.
 *
 * The source register is selected according to the shift compatibility setting.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the destination register.
 * @param y Index of the second register.
 */
void chip8_op_8xy6(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief Sets VX to VY minus VX and stores the no-borrow flag in VF.
 *
 * VF is set to 1 if no borrow occurs, otherwise 0.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the destination register.
 * @param y Index of the source register.
 */
void chip8_op_8xy7(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief Shifts VX one bit to the left and stores the most significant bit in VF.
 *
 * The source register is selected according to the shift compatibility setting.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the destination register.
 * @param y Index of the second register.
 */
void chip8_op_8xyE(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief Sets VX to a random byte masked with NN.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the destination register.
 * @param nn 8-bit bitmask.
 */
void chip8_op_Cxnn(Chip8 *chip8, uint8_t x, uint8_t nn);

/* Memory instructions */

/**
 * @brief Sets the index register I to address NNN.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param nnn Target memory address.
 */
void chip8_op_Annn(Chip8 *chip8, uint16_t nnn);

/**
 * @brief Adds VX to the index register I.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the source register.
 */
void chip8_op_Fx1E(Chip8 *chip8, uint8_t x);

/**
 * @brief Sets I to the memory address of the hexadecimal font sprite for VX.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the source register.
 */
void chip8_op_Fx29(Chip8 *chip8, uint8_t x);

/**
 * @brief Stores the decimal representation of VX in memory at I, I+1 and I+2.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the source register.
 */
void chip8_op_Fx33(Chip8 *chip8, uint8_t x);

/**
 * @brief Stores registers V0 through VX in memory starting at address I.
 *
 * The behavior of the index register after the operation depends on the
 * configured load/store compatibility setting.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the last register to store.
 */
void chip8_op_Fx55(Chip8 *chip8, uint8_t x);

/**
 * @brief Loads registers V0 through VX from memory starting at address I.
 *
 * The behavior of the index register after the operation depends on the
 * configured load/store compatibility setting.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the last register to load.
 */
void chip8_op_Fx65(Chip8 *chip8, uint8_t x);

/* Graphics instructions */

/**
 * @brief Clears the display framebuffer.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 */
void chip8_op_00E0(Chip8 *chip8);

/**
 * @brief Draws an 8xN sprite at coordinates VX, VY using data starting at I.
 *
 * Sets VF to 1 if any active pixel is erased by XOR drawing.
 * Sprite boundary behavior depends on the configured wrapping setting.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the register containing the horizontal coordinate.
 * @param y Index of the register containing the vertical coordinate.
 * @param n Number of sprite rows to draw.
 */
void chip8_op_Dxyn(Chip8 *chip8, uint8_t x, uint8_t y, uint8_t n);

/* Input instructions */

/**
 * @brief Skips the next instruction if the key specified by VX is pressed.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the register containing the key value.
 */
void chip8_op_Ex9e(Chip8 *chip8, uint8_t x);

/**
 * @brief Skips the next instruction if the key specified by VX is not pressed.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the register containing the key value.
 */
void chip8_op_ExA1(Chip8 *chip8, uint8_t x);

/**
 * @brief Waits for a key press and stores the key value in VX.
 *
 * Depending on the configuration, execution may also wait for the key release.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the destination register.
 */
void chip8_op_Fx0A(Chip8 *chip8, uint8_t x);

/**
 * @brief Handles a CHIP-8 key press event.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param key CHIP-8 key value (0x0-0xF).
 */
void chip8_key_press(Chip8 *chip8, uint8_t key);

/**
 * @brief Handles a CHIP-8 key release event.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param key CHIP-8 key value (0x0-0xF).
 */
void chip8_key_release(Chip8 *chip8, uint8_t key);

/* Timer and sound instructions */

/**
 * @brief Sets VX to the current delay timer value.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the destination register.
 */
void chip8_op_Fx07(Chip8 *chip8, uint8_t x);

/**
 * @brief Sets the delay timer to the value of VX.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the source register.
 */
void chip8_op_Fx15(Chip8 *chip8, uint8_t x);

/**
 * @brief Sets the sound timer to the value of VX.
 *
 * Sound remains active while the sound timer is greater than zero.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the source register.
 */
void chip8_op_Fx18(Chip8 *chip8, uint8_t x);

/**
 * @brief Updates the delay and sound timers.
 *
 * Each timer is decremented by one if its current value is greater than zero.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 */
void chip8_update_timers(Chip8 *chip8);

/**
 * @brief Checks whether the CHIP-8 sound timer is active.
 *
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @return true if the sound timer is greater than zero, false otherwise.
 */
bool chip8_is_sound_active(const Chip8 *chip8);

#endif