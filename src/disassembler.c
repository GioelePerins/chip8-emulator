
#include <stdio.h>
#include "disassembler.h"

/**
 * @brief Converts a CHIP-8 opcode into a human-readable instruction.
 *
 * Decodes the opcode and writes its assembly representation into the
 * provided buffer. Invalid or unsupported opcodes are identified
 * with an INVALID prefix.
 *
 * @param opcode 16-bit CHIP-8 opcode.
 * @param buffer Destination buffer for the disassembled instruction.
 * @param buffer_size Size of the destination buffer.
 * @return true if the opcode was successfully disassembled, false otherwise.
 */
bool chip8_disassemble(uint16_t opcode, char *buffer, size_t buffer_size) {

    // Validate the output buffer.
    if (buffer == NULL || buffer_size == 0) {
        return false;
    }

    // Extract opcode components.
    uint8_t type = (opcode & 0xF000) >> 12;

    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;
    uint8_t n = opcode & 0x000F;
    uint8_t NN = opcode & 0x00FF;
    uint16_t NNN = opcode & 0x0FFF;

    int written = -1;

    // Decode the opcode according to its instruction type.
    switch (type) {

        case 0x0:
            switch (opcode) {
                case 0x00E0:
                    written = snprintf(buffer, buffer_size, "CLS");
                    break;

                case 0x00EE:
                    written = snprintf(buffer, buffer_size, "RET");
                    break;

                default:
                    written = snprintf(buffer, buffer_size, "SYS %03X", NNN);
                    break;
            }
            break;

        case 0x1:
            written = snprintf(buffer, buffer_size, "JP %03X", NNN);
            break;

        case 0x2:
            written = snprintf(buffer, buffer_size, "CALL %03X", NNN);
            break;

        case 0x3:
            written = snprintf(buffer, buffer_size, "SE V%X, %02X", x, NN);
            break;

        case 0x4:
            written = snprintf(buffer, buffer_size, "SNE V%X, %02X", x, NN);
            break;

        case 0x5:
            if (n == 0)
                written = snprintf(buffer, buffer_size, "SE V%X, V%X", x, y);
            break;

        case 0x6:
            written = snprintf(buffer, buffer_size, "LD V%X, %02X", x, NN);
            break;

        case 0x7:
            written = snprintf(buffer, buffer_size, "ADD V%X, %02X", x, NN);
            break;

        case 0x8:
            switch (n) {
                case 0x0:
                    written = snprintf(buffer, buffer_size, "LD V%X, V%X", x, y);
                    break;

                case 0x1:
                    written = snprintf(buffer, buffer_size, "OR V%X, V%X", x, y);
                    break;

                case 0x2:
                    written = snprintf(buffer, buffer_size, "AND V%X, V%X", x, y);
                    break;

                case 0x3:
                    written = snprintf(buffer, buffer_size, "XOR V%X, V%X", x, y);
                    break;

                case 0x4:
                    written = snprintf(buffer, buffer_size, "ADD V%X, V%X", x, y);
                    break;

                case 0x5:
                    written = snprintf(buffer, buffer_size, "SUB V%X, V%X", x, y);
                    break;

                case 0x6:
                    written = snprintf(buffer, buffer_size, "SHR V%X", x);
                    break;

                case 0x7:
                    written = snprintf(buffer, buffer_size, "SUBN V%X, V%X", x, y);
                    break;

                case 0xE:
                    written = snprintf(buffer, buffer_size, "SHL V%X", x);
                    break;
            }
            break;

        case 0x9:
            if (n == 0)
                written = snprintf(buffer, buffer_size, "SNE V%X, V%X", x, y);
            break;

        case 0xA:
            written = snprintf(buffer, buffer_size, "LD I, %03X", NNN);
            break;

        case 0xB:
            written = snprintf(buffer, buffer_size, "JP V0, %03X", NNN);
            break;

        case 0xC:
            written = snprintf(buffer, buffer_size, "RND V%X, %02X", x, NN);
            break;

        case 0xD:
            written = snprintf(buffer, buffer_size, "DRW V%X, V%X, %X", x, y, n);
            break;

        case 0xE:
            if (NN == 0x9E)
                written = snprintf(buffer, buffer_size, "SKP V%X", x);
            else if (NN == 0xA1)
                written = snprintf(buffer, buffer_size, "SKNP V%X", x);
            break;

        case 0xF:
            switch (NN) {
                case 0x07:
                    written = snprintf(buffer, buffer_size, "LD V%X, DT", x);
                    break;

                case 0x0A:
                    written = snprintf(buffer, buffer_size, "LD V%X, K", x);
                    break;

                case 0x15:
                    written = snprintf(buffer, buffer_size, "LD DT, V%X", x);
                    break;

                case 0x18:
                    written = snprintf(buffer, buffer_size, "LD ST, V%X", x);
                    break;

                case 0x1E:
                    written = snprintf(buffer, buffer_size, "ADD I, V%X", x);
                    break;

                case 0x29:
                    written = snprintf(buffer, buffer_size, "LD F, V%X", x);
                    break;

                case 0x33:
                    written = snprintf(buffer, buffer_size, "BCD V%X", x);
                    break;

                case 0x55:
                    written = snprintf(buffer, buffer_size, "LD [I], V%X", x);
                    break;

                case 0x65:
                    written = snprintf(buffer, buffer_size, "LD V%X, [I]", x);
                    break;
            }
            break;
    }

    // Handle unsupported or invalid opcodes.
    if (written == -1) {
        int invalid_written = snprintf(buffer, buffer_size, "INVALID %04X", opcode);

        if (invalid_written < 0 || (size_t)invalid_written >= buffer_size) {
            buffer[0] = '\0';
        }

        return false;
    }

    // Check whether the formatted instruction fits in the buffer.
    if ((size_t)written >= buffer_size) {
        buffer[0] = '\0';
        return false;
    }

    return true;
}
