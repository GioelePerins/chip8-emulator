#include <stdio.h>
#include <string.h>
#include "..\src\disassembler.h"

int main(void) {
    char buffer[32];

    uint16_t opcodes[] = {
        0x00E0, // CLS
        0x6A42, // LD VA, 42
        0x8AB4, // ADD VA, VB
        0x8AB8  // INVALID
    };

    for (size_t i = 0; i < sizeof(opcodes) / sizeof(opcodes[0]); i++) {
        bool result = chip8_disassemble(opcodes[i], buffer, sizeof(buffer));

        printf("Opcode: %04X | Result: %s | Instruction: %s\n",
               opcodes[i],
               result ? "OK" : "INVALID",
               buffer);
    }

    // Buffer insufficiente
    char small_buffer[2];
    printf("Small buffer: %s\n",
        chip8_disassemble(0x00E0, small_buffer, sizeof(small_buffer))
        ? "OK" : "FAIL");

    // Buffer NULL
    printf("NULL buffer: %s\n",
        chip8_disassemble(0x00E0, NULL, 10)
        ? "OK" : "FAIL");

    // Dimensione zero
    printf("Zero size: %s\n",
        chip8_disassemble(0x00E0, buffer, 0)
        ? "OK" : "FAIL");

    return 0;
}