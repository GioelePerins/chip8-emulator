#ifndef DISASSEMBLER_H
#define DISASSEMBLER_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/**
 * @brief Converts a CHIP-8 opcode into a human-readable assembly instruction.
 *
 * @param opcode CHIP-8 opcode to disassemble.
 * @param buffer Destination buffer.
 * @param buffer_size Size of the destination buffer.
 * @return true if the instruction was successfully disassembled and written to the buffer, false otherwise.
 */
bool chip8_disassemble(uint16_t opcode, char *buffer, size_t buffer_size);

#endif