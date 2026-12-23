#ifndef CHIP8_H
#define CHIP8_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef struct {
    uint8_t RAM[4096];
    uint8_t V[16];
    uint16_t I;
    uint16_t PC;
    uint16_t stack[16];
    uint8_t SP;
    uint8_t display[64 * 32];
    uint8_t delay_timer;
    uint8_t sound_timer;
    uint8_t keys[16];
    uint8_t waiting_register;
    bool display_changed;

    bool shift_uses_vy;
    bool load_store_increments_i;
    bool jump_uses_vx;
    bool sprite_wrapping;

    bool trace_instructions;
    bool fx0a_wait_for_release;
    bool waiting_for_key_release;
    bool waiting_for_key;
    uint8_t pressed_key;



    
    bool halted;

} Chip8;

// Initialization
void chip8_init(Chip8 *chip8);

// ROM loading
bool chip8_load_program(Chip8 *chip8, const uint8_t *data, size_t size);

// fetch instruction
uint16_t chip8_fetch(Chip8 *chip8);

// Instruction execution: https://chip8.gulrak.net/reference/opcodes/

// --------------- CONTROL FLOW -------------------

/**
 * @brief return from subroutine to address pulled from stack
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 */
void chip8_op_00ee(Chip8 *chip8);

/**
 * @brief jump to address NNN
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param nnn Immediate 16-bit value.
 */
void chip8_op_1nnn(Chip8 *chip8, uint16_t nnn);

/**
 * @brief push return address onto stack and call subroutine at address NNN
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param nnn Address of called subroutine. 
 */
void chip8_op_2nnn(Chip8 *chip8, uint16_t nnn);

/**
 * @brief skip next opcode if vX == NN
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the source register.
 * @param nn Immediate 8-bit value.
 */
void chip8_op_3xnn(Chip8 *chip8, uint8_t x, uint8_t nn);

/**
 * @brief skip next opcode if vX != NN
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the source register.
 * @param nn Immediate 8-bit value.
 */
void chip8_op_4xnn(Chip8 *chip8, uint8_t x, uint8_t nn);

/**
 * @brief skip next opcode if vX == vY
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the first register.
 * @param y Index of the second register.
 */
void chip8_op_5xy0(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief skip next opcode if vX != vY
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the first register.
 * @param y Index of the second register.
 */
void chip8_op_9xy0(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief jump to address NNN + v0
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param nnn Immediate 16-bit value.
 */
void chip8_op_Bnnn(Chip8 *chip8, uint16_t nnn);

// --------------- REGISTER AND ARITHMETIC -------------------

/**
 * @brief set vX to NN
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the destination register.
 * @param nn Immediate 8-bit value.
 */
void chip8_op_6xnn(Chip8 *chip8, uint8_t x, uint8_t nn);

/**
 * @brief add NN to vX
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the destination register.
 * @param nn Immediate 8-bit value.
 */
void chip8_op_7xnn(Chip8 *chip8, uint8_t x, uint8_t nn);

/**
 * @brief set vX to the value of vY
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the destination register.
 * @param y Index of the source register.
 */
void chip8_op_8xy0(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief set vX to the result of bitwise vX OR vY
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the destination register.
 * @param y Index of the source register.
 */
void chip8_op_8xy1(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief set vX to the result of bitwise vX AND vY
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the vX register.
 * @param y Index of the vY register.
 */
void chip8_op_8xy2(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief set vX to the result of bitwise vX XOR vY
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the vX register.
 * @param y Index of the vY register.
 */
void chip8_op_8xy3(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief add vY to vX, vF is set to 1 if an overflow happened, to 0 if not, even if X=F!
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the vX register.
 * @param y Index of the vY register.
 */
void chip8_op_8xy4(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief subtract vY from vX, vF is set to 0 if an underflow happened, to 1 if not, even if X=F!
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the vX register.
 * @param y Index of the vY register.
 */
void chip8_op_8xy5(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief shift vX one bit to the right, set vF to the bit shifted out, even if X=F!
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the vX register.
 * @param y Index of the vY register.
 */
void chip8_op_8xy6(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief set vX to the result of subtracting vX from vY, vF is set to 0 if an underflow happened, to 1 if not, even if X=F!
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the vX register.
 * @param y Index of the vY register.
 */
void chip8_op_8xy7(Chip8 *chip8, uint8_t x, uint8_t y);

/**
 * @brief shift vX one bit to the left, set vF to the bit shifted out, even if X=F!
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the vX register.
 * @param y Index of the vY register.
 */
void chip8_op_8xyE(Chip8 *chip8, uint8_t x, uint8_t);

/**
 * @brief set vx to a random value masked (bitwise AND) with NN
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the destination register.
 * @param nn Immediate 8-bit value.
 */
void chip8_op_Cxnn(Chip8 *chip8, uint8_t x, uint8_t nn);


// --------------- MEMORY OPERATIONS -------------------

/*
ANNN	Load indirizzo in I
FX1E	Add VX a I
FX29	Indirizzo sprite carattere
FX33	Conversione BCD
FX55	Store registri in RAM
FX65	Load registri da RAM

*/

/**
 * @brief set I to NNN
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param nnn Immediate 16-bit value.
 */
void chip8_op_Annn(Chip8 *chip8, uint16_t nnn);

/**
 * @brief add vX to I
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the vX register.
 */
void chip8_op_Fx1E(Chip8 *chip8, uint8_t x);

/**
 * @brief set I to the 5 line high hex sprite for the lowest nibble in vX
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the vX register.
 */
void chip8_op_Fx29(Chip8 *chip8, uint8_t x);

/**
 * @brief write the value of vX as BCD value at the addresses I, I+1 and I+2
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the vX register.
 */
void chip8_op_Fx33(Chip8 *chip8, uint8_t x);

/**
 * @brief write the content of v0 to vX at the memory pointed to by I, I is incremented by X+1
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the vX register.
 */
void chip8_op_Fx55(Chip8 *chip8, uint8_t x);

/**
 * @brief read the bytes from memory pointed to by I into the registers v0 to vX, I is incremented by X+1
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the vX register.
 */
void chip8_op_Fx65(Chip8 *chip8, uint8_t x);

// --------------- GRAPHIC -------------------

/*
Opcode	Operazione
00E0	Clear display
DXYN	Draw sprite
*/

/**
 * @brief clear the screen
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 */
void chip8_op_00E0(Chip8 *chip8);

/**
 * @brief draw 8xN pixel sprite at position vX, vY with data starting at the address in I, I is not changed
 * 
 * @param chip8 Pointer to the CHIP-8 machine state.
 * @param x Index of the register containing the horizontal coordinate.
 * @param y Index of the register containing the vertical coordinate.
 * @param n Number of sprite rows to draw (0-15).
 */
void chip8_op_Dxyn(Chip8 *chip8, uint8_t x, uint8_t y, uint8_t n);




// --------------- INPUT -------------------

/*
EX9E	Skip se tasto premuto
EXA1	Skip se tasto non premuto
FX0A	Attendi pressione di un tasto
*/

/**
 * @brief skip next opcode if key in the lower 4 bits of vX is pressed 
 * 
 * @param chip8 chip8 Pointer to the CHIP-8 emulator state.
 * @param x Index of the register containing the key value.
 */
void chip8_op_Ex9e(Chip8 *chip8, uint8_t x);

/**
 * @brief skip next opcode if key in the lower 4 bits of vX is not pressed 
 * 
 * @param chip8 chip8 Pointer to the CHIP-8 emulator state.
 * @param x Index of the register containing the key value.
 */
void chip8_op_ExA1(Chip8 *chip8, uint8_t x);

/**
 * @brief wait for a key pressed and released and set vX to it
 * 
 * @param chip8 chip8 Pointer to the CHIP-8 emulator state.
 * @param x Index of the destination register. 
 */
void chip8_op_Fx0A(Chip8 *chip8, uint8_t x);

/**
 * @brief Handles a CHIP-8 key press event.
 * 
 * @param chip8 chip8 Pointer to the CHIP-8 emulator state.
 * @param key CHIP-8 key value (0x0-0xF).
 */
void chip8_key_press(Chip8 *chip8, uint8_t key);

/**
 * @brief Handles a CHIP-8 key press event.
 * 
 * @param chip8 chip8 Pointer to the CHIP-8 emulator state.
 * @param key CHIP-8 key value (0x0-0xF).
 */
void chip8_key_release(Chip8 *chip8, uint8_t key);

// --------------- TIMERS AND AUDIO -------------------

/*
FX07	Leggi Delay Timer
FX15	Imposta Delay Timer
FX18	Imposta Sound Timer
*/

/**
 * @brief set vX to the value of the delay timer
 * 
 * @param chip8 Pointer to the CHIP-8 emulator state.
 * @param x Index of the destination register.
 */
void chip8_op_Fx07(Chip8 *chip8, uint8_t x);

/**
 * @brief set delay timer to vX
 * 
 * @param chip8 Pointer to the CHIP-8 emulator state.
 * @param x Index of the source register.
 */
void chip8_op_Fx15(Chip8 *chip8, uint8_t x);

/**
 * @brief set sound timer to vX, sound is played as long as the sound timer reaches zero
 * 
 * @param chip8 Pointer to the CHIP-8 emulator state.
 * @param x Index of the source register.
 */
void chip8_op_Fx18(Chip8 *chip8, uint8_t x);

void chip8_update_timers(Chip8 *chip8);

/**
 * @brief Checks whether the CHIP-8 sound timer is active.
 *
 * @param chip8 Pointer to the CHIP-8 emulator state.
 * @return true if the sound timer is greater than zero, false otherwise.
 */
bool chip8_is_sound_active(const Chip8 *chip8);

// Instruction decoding
bool chip8_decode(Chip8 *chip8, uint16_t opcode);

void chip8_cycle(Chip8 *chip8);

#endif