#include "input.h"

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

bool input_update(Chip8 *chip8) {
    SDL_Event event;

    while (SDL_PollEvent(&event)) {

        // printf("Evento ricevuto: %d\n", event.type);

        switch (event.type) {
            case SDL_KEYDOWN: {
                int key = input_map_key(event.key.keysym.sym);


    //             printf("Tasto ricevuto: %d, mappato: %d\n", event.key.keysym.sym, key);

                if (key == 0xFF || event.key.repeat != 0) {
                    continue;
                }

                chip8_key_press(chip8, key);
                // printf("Valore keys[1] dopo key_press: %d\n", chip8->keys[1]);
                return true;

                break;
            }

            case SDL_KEYUP: {
                int key = input_map_key(event.key.keysym.sym);

                if (key == 0xFF) {
                    continue;
                }

                chip8_key_release(chip8, key);
                return true;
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