
#include "input.h"

/**
 * @brief Maps an SDL keyboard key to a CHIP-8 keypad key.
 *
 * Uses the following keyboard layout:
 *
 * 1 2 3 4  ->  1 2 3 C
 * Q W E R  ->  4 5 6 D
 * A S D F  ->  7 8 9 E
 * Z X C V  ->  A 0 B F
 *
 * @param key SDL keyboard key code.
 * @return CHIP-8 key index (0x0-0xF), or 0xFF if unmapped.
 */
uint8_t input_map_key(SDL_Keycode key) {
    switch (key) {
        case SDLK_1: return 0x1;
        case SDLK_2: return 0x2;
        case SDLK_3: return 0x3;
        case SDLK_4: return 0xC;

        case SDLK_q: return 0x4;
        case SDLK_w: return 0x5;
        case SDLK_e: return 0x6;
        case SDLK_r: return 0xD;

        case SDLK_a: return 0x7;
        case SDLK_s: return 0x8;
        case SDLK_d: return 0x9;
        case SDLK_f: return 0xE;

        case SDLK_z: return 0xA;
        case SDLK_x: return 0x0;
        case SDLK_c: return 0xB;
        case SDLK_v: return 0xF;

        default: return 0xFF;
    }
}

/**
 * @brief Processes pending SDL events and updates the CHIP-8 keypad state.
 *
 * Handles key presses, key releases, and application quit events.
 * Repeated key-down events and unmapped keys are ignored.
 *
 * @param chip8 Pointer to the CHIP-8 emulator state.
 * @return true if the application should continue running,
 *         false if the pointer is NULL or a quit event was received.
 */
bool input_update(Chip8 *chip8) {

    if (!chip8) {
        return false;
    }

    SDL_Event event;

    while (SDL_PollEvent(&event)) {

        switch (event.type) {
            case SDL_KEYDOWN: {
                int key = input_map_key(event.key.keysym.sym);

                if (key == 0xFF || event.key.repeat != 0) {
                    continue;
                }

                chip8_key_press(chip8, key);
                break;
            }

            case SDL_KEYUP: {
                int key = input_map_key(event.key.keysym.sym);

                if (key == 0xFF) {
                    continue;
                }

                chip8_key_release(chip8, key);
                break;
            }

            case SDL_QUIT:
                return false;

            default:
                break;
        }
    }

    return true;
}
