#include <stddef.h>
#include <stdio.h>
#include "chip8.h"

void chip8_init(Chip8 *chip8) {

    for (size_t  i = 0; i < sizeof(chip8->RAM); i++) {
        chip8->RAM[i] = 0x00;
    }

    for (size_t  i = 0; i < sizeof(chip8->V); i++) {
        chip8->V[i] = 0x00;
    }

    for (size_t  i = 0; i < sizeof(chip8->stack) / sizeof(chip8->stack[0]); i++) {
        chip8->stack[i] = 0x00;
    }

    for (size_t  i = 0; i < sizeof(chip8->display); i++) {
        chip8->display[i] = 0x00;
    }

    chip8->I = 0x000;
    chip8->PC = 0x200;
    chip8->SP = 0x00;
    chip8->delay_timer = 0x00;
    chip8->sound_timer = 0x00;
}

// ROM loading
int chip8_load_rom(Chip8 *chip8, const char *filename) {
    FILE* file = fopen(filename, "rb");

    if (!file) {
        return -1;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return -1;
    }

    long file_size = ftell(file);

    if (file_size == -1L || file_size <= 0) {
        fclose(file);
        return -1;
    }

    size_t rom_size = (size_t)file_size;
    size_t max_rom_size = sizeof(chip8->RAM) - 0x200;

    if (rom_size > max_rom_size) {
        fclose(file);
        return -1;
    }


    if (fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        return -1;
    }

    size_t bytes_read = fread(&chip8->RAM[0x200], 1, rom_size, file);

    if (bytes_read != rom_size) {
        fclose(file);
        return -1;
    }

    if (fclose(file) != 0) {
        return -1;
    }

    chip8->PC = 0x200;


    return 0;
}

uint16_t chip8_fetch(Chip8 *chip8) {
    uint16_t opcode = ((uint16_t)chip8->RAM[chip8->PC] << 8) | chip8->RAM[chip8->PC + 1];
    chip8->PC += 2;
    return opcode;
}

void chip8_op_6xnn(Chip8 *chip8, uint8_t x, uint8_t nn) {
    chip8->V[x] = nn;
}

void chip8_op_7xnn(Chip8 *chip8, uint8_t x, uint8_t nn) {
    chip8->V[x] += nn;
}

void chip8_op_1nnn(Chip8 *chip8, uint16_t nnn) {
    chip8->PC = nnn;
}

void chip8_op_2nnn(Chip8 *chip8, uint16_t nnn) {
    if (chip8->SP >= sizeof(chip8->stack) / sizeof(chip8->stack[0]))
        return;
    chip8->stack[chip8->SP] = chip8->PC;
    chip8->SP++;
    chip8->PC = nnn;

}

void chip8_op_00ee(Chip8 *chip8) {
    if (chip8->SP == 0)
        return;
    
    chip8->SP--;
    chip8->PC = chip8->stack[chip8->SP];
    chip8->stack[chip8->SP] = 0;

}

// 8 opcodes
void chip8_op_8xy0(Chip8 *chip8, uint8_t x, uint8_t y) {
    
    chip8->V[x] = chip8->V[y];

}

void chip8_op_8xy1(Chip8 *chip8, uint8_t x, uint8_t y) {
    uint8_t result = chip8->V[x] | chip8->V[y];
    chip8->V[x] = result;
}

void chip8_op_8xy2(Chip8 *chip8, uint8_t x, uint8_t y) {
    uint8_t result = chip8->V[x] & chip8->V[y];
    chip8->V[x] = result;
}

void chip8_op_8xy3(Chip8 *chip8, uint8_t x, uint8_t y) {
    uint8_t result = chip8->V[x] ^ chip8->V[y];
    chip8->V[x] = result;
}

void chip8_op_8xy4(Chip8 *chip8, uint8_t x, uint8_t y) {
    int temp = chip8->V[x] + chip8->V[y];
    uint8_t result = temp & 0xFF;
    uint8_t carry = temp > 255 ? 1 : 0;

    chip8->V[x] = result;
    chip8->V[15] = carry;
    
}

void chip8_op_8xy5(Chip8 *chip8, uint8_t x, uint8_t y) {
    int temp = chip8->V[x] - chip8->V[y];
    uint8_t result = temp & 0xFF;
    uint8_t borrow = temp < 0 ? 0 : 1;

    chip8->V[x] = result;
    chip8->V[15] = borrow;
    
}

void chip8_op_8xy6(Chip8 *chip8, uint8_t x) {
    uint8_t last_digit = chip8->V[x] & 0x1;
    uint8_t result = chip8->V[x] >> 1;

    chip8->V[x] = result;
    chip8->V[15] = last_digit;

}

void chip8_op_8xy7(Chip8 *chip8, uint8_t x, uint8_t y) {
    int temp = chip8->V[y] - chip8->V[x];
    uint8_t result = temp & 0xFF;
    uint8_t borrow = temp < 0 ? 0 : 1;

    chip8->V[x] = result;
    chip8->V[15] = borrow;
    
}

void chip8_op_8xyE(Chip8 *chip8, uint8_t x) {
    uint8_t last_digit = (chip8->V[x] & 0x80) >> 7;
    uint8_t result = chip8->V[x] << 1;

    chip8->V[x] = result;
    chip8->V[15] = last_digit;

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

void chip8_decode(Chip8 *chip8, uint16_t opcode) {

    // uint8_t x = (opcode & 0x0F00) >> 8;
    // uint8_t y = (opcode & 0x00F0) >> 4;
    // uint8_t n = (opcode & 0x000F);
    // uint8_t NN = (opcode & 0x00FF);
    // uint8_t NNN = (opcode & 0x0FFF);

    uint8_t type = (opcode & 0xF000) >> 12;

    switch (type) {
    case 0x6:{
        uint8_t x = (opcode & 0x0F00) >> 8;
        uint8_t nn = (opcode & 0x00FF);
        chip8_op_6xnn(chip8, x, nn);
        break;
    }

    case 0x7:{
        uint8_t x = (opcode & 0x0F00) >> 8;
        uint8_t nn = (opcode & 0x00FF);
        chip8_op_7xnn(chip8, x, nn);
        break;
    }
    
    case 0x1:{
        uint16_t nnn = (opcode & 0x0FFF);
        chip8_op_1nnn(chip8, nnn);
        break;
    }

    case 0x2: {
        uint16_t nnn = (opcode & 0x0FFF);
        chip8_op_2nnn(chip8, nnn);
        break;
    }

    case 0x0: {
        if (opcode == 0x00EE) {
            chip8_op_00ee(chip8);
        }
        break;
    }

    case 0x8: {
        uint8_t operation = (opcode & 0x000F);
        uint8_t x = (opcode & 0x0F00) >> 8;
        uint8_t y = (opcode & 0x00F0) >> 4;

        switch (operation) {
        case 0x0:
            chip8_op_8xy0(chip8, x, y);
            break;

        case 0x1:
            chip8_op_8xy1(chip8, x, y);
            break;
        
        case 0x2:
            chip8_op_8xy2(chip8, x, y);
            break;
        
        case 0x3:
            chip8_op_8xy3(chip8, x, y);
            break;

        case 0x4:
            chip8_op_8xy4(chip8, x, y);
            break;

        case 0x5:
            chip8_op_8xy5(chip8, x, y);
            break;
        
        case 0x6:
            chip8_op_8xy6(chip8, x);
            break;
        
        case 0x7:
            chip8_op_8xy7(chip8, x, y);
            break;

        case 0xE:
            chip8_op_8xyE(chip8, x);
            break;
            

        default:
            break;
        }
        break;
    }

    case 0x3: {
        uint8_t x = (opcode & 0x0F00) >> 8;
        uint8_t nn = (opcode & 0x00FF);
        chip8_op_3xnn(chip8, x, nn);
        break;
    }

    case 0x4: {
        uint8_t x = (opcode & 0x0F00) >> 8;
        uint8_t nn = (opcode & 0x00FF);
        chip8_op_4xnn(chip8, x, nn);
        break;
    }

    default:
        break;
    }
}


void chip8_cycle(Chip8 *chip8) {
    uint16_t opcode = chip8_fetch(chip8);

    chip8_decode(chip8, opcode);
}