#define SDL_MAIN_HANDLED

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdarg.h>

#include "chip8.h"
#include "display.h"
#include "input.h"
#include "config.h"
#include "audio.h"
#include "rom.h"


#define CONFIG_PATH "config.json"
// ROM: https://github.com/Timendus/chip8-test-suite/tree/main

void log_error(const char *format, ...) {
    va_list list;
    va_start(list, format);

    fprintf(stderr, "\n\033[1;31m[ ERROR ]\033[0m\t");
    vfprintf(stderr, format, list);
    fprintf(stderr, "\n\n");

    va_end(list);
}


int main(int argc, char *argv[]) {

    if (argc != 2) {
        // fprintf(stderr, "Usage: %s <ROM_PATH>\n", argv[0]);
        log_error("Usage: %s <ROM_PATH>", argv[0]);

        return 1;
    }

    srand((unsigned int)time(NULL));


    int exit_code = 1;

    bool sdl_initialized = false;
    bool display_initialized = false;
    bool audio_initialized = false;

    Display display = {0};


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
    chip8.trace_instructions = config.debug.trace_instructions;
    chip8.sprite_wrapping = config.chip8.sprite_wrapping;
    chip8.fx0a_wait_for_release = config.chip8.fx0a_wait_for_release;


    uint8_t *rom_data = NULL;
    size_t rom_size = 0;
    
    RomLoadResult load_result = rom_load_file(argv[1], &rom_data, &rom_size);

    if (load_result != ROM_LOAD_OK) {
        // fprintf(stderr,
        //     "\n\033[1;31m[ ROM LOADER ERROR ]\033[0m\n"
        //     "\033[1;37mFile: %s\033[0m\n"
        //     "\033[1;37mReason: %s\033[0m\n\n",
        //     argv[1],
        //     rom_load_error_string(load_result)
        // );
        log_error("Unable to load ROM '%s': %s",
            argv[1],
            rom_load_error_string(load_result)
        );
        exit_code = 1;
        goto cleanup;
    }

    if (!chip8_load_program(&chip8, rom_data, rom_size)) {
        // fprintf(stderr, "Error: unable to load ROM '%s'\n", argv[1]);
        log_error("Unable to load ROM '%s'", argv[1]);

        exit_code = 1;

        goto cleanup;
    }


    // Initialize SDL
    SDL_SetMainReady();

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_AUDIO) != 0) {
        // fprintf(stderr, "SDL initialization failed: %s\n", SDL_GetError());
        log_error("SDL initialization failed: %s", SDL_GetError());
        exit_code = 1;
        goto cleanup;
    }

    sdl_initialized = true;

    // Initialize display

    SDL_Color background_color = {
        config.display.background_color.r,
        config.display.background_color.g,
        config.display.background_color.b,
        255
    };

    SDL_Color foreground_color = {
        config.display.foreground_color.r,
        config.display.foreground_color.g,
        config.display.foreground_color.b,
        255
    };

    if (!display_init(&display, config.display.display_scale, background_color, foreground_color)) {
        // fprintf(stderr, "Display initialization failed: %s\n", SDL_GetError());
        log_error("Display initialization failed: %s", SDL_GetError());
        exit_code = 1;
        goto cleanup;
    }

    display_initialized = true;

    // Initialize audio
    if (!audio_init()) {
        // fprintf(stderr, "Audio initialization failed: %s\n", SDL_GetError());
        log_error("Audio initialization failed: %s", SDL_GetError());
        exit_code = 1;
        goto cleanup;
    }

    audio_initialized = true;



    // Initialize timing
    Uint64 frequency = SDL_GetPerformanceFrequency();
    Uint64 previous_time = SDL_GetPerformanceCounter();

    if (frequency == 0) {
        log_error("Unable to initialize performance counter.");
        goto cleanup;
    }

    bool running = true;

    double cpu_accumulator = 0.0;
    double timer_accumulator = 0.0;
    double render_accumulator = 0.0;

    double cpu_interval = 1.0 / config.cpu.cpu_frequency;
    double timer_interval = 1.0 / config.cpu.timer_frequency;
    double render_interval = 1.0 / 60.0;

    bool audio_playing = false;

    // Main loop
    while (running && input_update(&chip8)) {

        Uint64 current_time = SDL_GetPerformanceCounter();

        double elapsed = (double)(current_time - previous_time) / frequency;
        previous_time = current_time;

        if (elapsed > 0.1) {
            elapsed = 0.1;
        }

        cpu_accumulator += elapsed;
        timer_accumulator += elapsed;
        render_accumulator += elapsed;


        // Update timers
        while (timer_accumulator >= timer_interval) {

            chip8_update_timers(&chip8);
            timer_accumulator -= timer_interval;
        }

        if (chip8_is_sound_active(&chip8) && !audio_playing) {
            audio_start();
            audio_playing = true;
        }
        else if (!chip8_is_sound_active(&chip8) && audio_playing) {
            audio_stop();
            audio_playing = false;
        }


        // Execute CPU instructions
        if (!chip8.waiting_for_key && !chip8.waiting_for_key_release && !chip8.halted) {

            uint32_t cycles = 0;

            while (cpu_accumulator >= cpu_interval &&
                cycles < config.cpu.max_catchup_cycles) {

                chip8_cycle(&chip8);

                cpu_accumulator -= cpu_interval;
                cycles++;

                if (chip8.halted || chip8.waiting_for_key || chip8.waiting_for_key_release) {
                    break;
                }
            }

        } else {

            // Do not accumulate CPU cycles while waiting for input
            cpu_accumulator = 0.0;
        }


        // Stop if an invalid opcode was encountered
        if (chip8.halted) {
            // fprintf(stderr, "Emulator halted due to an invalid opcode.\n");
            log_error("Emulator halted due to an invalid opcode.");
            running = false;
        }


        // Render at 60 Hz
        if (render_accumulator >= render_interval) {

            display_update(&display, chip8.display);

            chip8.display_changed = false;

            render_accumulator = 0.0;
        }

        SDL_Delay(1);
    }
   

    exit_code = chip8.halted ? 1 : 0;

cleanup:

    free(rom_data);
    rom_data = NULL;

    if (audio_initialized) {
        audio_stop();
        audio_close();
    }

    if (display_initialized) {
        display_close(&display);
    }

    if (sdl_initialized) {
        SDL_Quit();
    }

    return exit_code;
}