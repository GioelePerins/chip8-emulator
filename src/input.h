
#ifndef INPUT_H
#define INPUT_H

#include <stdint.h>
#include <SDL2/SDL.h>
#include <stdbool.h>
#include "chip8.h"

/**
 * @brief Maps an SDL keyboard key to a CHIP-8 keypad key.
 *
 * @param key SDL keyboard key code.
 * @return CHIP-8 key index (0x0-0xF), or 0xFF if unmapped.
 */
uint8_t input_map_key(SDL_Keycode key);

/**
 * @brief Processes pending SDL events and updates the CHIP-8 keypad state.
 *
 * Handles key presses, key releases, and application quit events.
 *
 * @param chip8 Pointer to the CHIP-8 emulator state.
 * @return true if the application should continue running,
 *         false if a quit event was received.
 */
bool input_update(Chip8 *chip8);

#endif
