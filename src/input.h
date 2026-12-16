#ifndef INPUT_H
#define INPUT_H

#include <stdint.h>
#include <SDL2/SDL.h>
#include <stdbool.h>
#include "chip8.h"

uint8_t input_map_key(SDL_Keycode key);
bool input_update(Chip8 *chip8);

#endif