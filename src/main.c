#define SDL_MAIN_HANDLED

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <SDL2/SDL.h>

#include "chip8.h"
#include "display.h"
#include "input.h"
#include "config.h"

#define CONFIG_PATH "../config.json"

int main(int argc, char *argv[]) {

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <ROM_PATH>\n", argv[0]);
        return 1;
    }

    srand((unsigned int)time(NULL));

    Config config;

    if (!config_load(&config, CONFIG_PATH)) {
        fprintf(stderr, "Warning: unable to load configuration. Using defaults.\n");
    }

    // Initialize CHIP-8
    Chip8 chip8;
    chip8_init(&chip8);

    chip8.shift_uses_vy = config.chip8.shift_uses_vy;
    chip8.load_store_increments_i = config.chip8.load_store_increments_i;
    chip8.jump_uses_vx = config.chip8.jump_uses_vx;

    if (chip8_load_rom(&chip8, argv[1]) != 0) {
        fprintf(stderr, "Error: unable to load ROM '%s'\n", argv[1]);
        return 1;
    }

    // Initialize SDL
    SDL_SetMainReady();

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
        fprintf(stderr, "SDL initialization failed: %s\n", SDL_GetError());
        return 1;
    }

    // Initialize display
    Display display;

    if (!display_init(&display, config.display.display_scale)) {
        fprintf(stderr, "Display initialization failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    // Initialize timing
    Uint64 frequency = SDL_GetPerformanceFrequency();

    Uint64 previous_cpu_time = SDL_GetPerformanceCounter();
    Uint64 previous_timer_time = previous_cpu_time;

    bool running = true;

    // Main loop
    while (running && input_update(&chip8)) {

        Uint64 current_time = SDL_GetPerformanceCounter();

        // Update CHIP-8 timers at 60 Hz
        while ((double)(current_time - previous_timer_time) / frequency >= 1.0 / config.cpu.timer_frequency) {
            chip8_update_timers(&chip8);
            previous_timer_time += frequency / config.cpu.timer_frequency;
        }

        // Execute CPU instructions at 600 Hz
        if (!chip8.waiting_for_key && !chip8.halted) {

            while ((double)(current_time - previous_cpu_time) / frequency >= 1.0 / config.cpu.cpu_frequency) {

                chip8_cycle(&chip8);
                previous_cpu_time += frequency / config.cpu.cpu_frequency;

                if (chip8.halted || chip8.waiting_for_key) {
                    break;
                }
            }

        } else {
            // Avoid accumulating CPU cycles while waiting for input
            previous_cpu_time = current_time;
        }

        // Stop if an invalid opcode was encountered
        if (chip8.halted) {
            fprintf(stderr, "Emulator halted due to an invalid opcode.\n");
            running = false;
        }

        // Update display only when the framebuffer changes
        if (chip8.display_changed) {
            display_update(&display, chip8.display);
            chip8.display_changed = false;
        }

        SDL_Delay(1);
    }

    // Cleanup
    display_close(&display);
    SDL_Quit();

    return chip8.halted ? 1 : 0;
}