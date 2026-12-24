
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

// ROM test suite: https://github.com/Timendus/chip8-test-suite/tree/main

/**
 * @brief Prints a formatted error message to stderr.
 *
 * Uses ANSI escape sequences to highlight the error label.
 *
 * @param format Format string.
 * @param ... Additional arguments for the format string.
 */
static void log_error(const char *format, ...) {
    va_list list;
    va_start(list, format);

    fprintf(stderr, "\n\033[1;31m[ ERROR ]\033[0m\t");
    vfprintf(stderr, format, list);
    fprintf(stderr, "\n\n");

    va_end(list);
}


int main(int argc, char *argv[]) {

    // Check command-line arguments.
    if (argc != 2) {
        log_error("Usage: %s <ROM_PATH>", argv[0]);
        return 1;
    }

    // Initialize the random number generator.
    srand((unsigned int)time(NULL));


    int exit_code = 1;

    // Track initialized resources to ensure safe cleanup.
    bool sdl_initialized = false;
    bool display_initialized = false;
    bool audio_initialized = false;

    Display display = {0};


    // Load configuration, falling back to default values if loading fails.
    Config config;

    if (!config_load(&config, CONFIG_PATH)) {
        fprintf(stderr, "Warning: unable to load configuration. Using defaults.\n");
    }


    // Initialize CHIP-8 and apply configuration settings.
    Chip8 chip8;
    chip8_init(&chip8);

    chip8.shift_uses_vy = config.chip8.shift_uses_vy;
    chip8.load_store_increments_i = config.chip8.load_store_increments_i;
    chip8.jump_uses_vx = config.chip8.jump_uses_vx;
    chip8.trace_instructions = config.debug.trace_instructions;
    chip8.sprite_wrapping = config.chip8.sprite_wrapping;
    chip8.fx0a_wait_for_release = config.chip8.fx0a_wait_for_release;


    // Load ROM data from the specified file.
    uint8_t *rom_data = NULL;
    size_t rom_size = 0;

    RomLoadResult load_result = rom_load_file(argv[1], &rom_data, &rom_size);

    if (load_result != ROM_LOAD_OK) {
        log_error("Unable to load ROM '%s': %s",
            argv[1],
            rom_load_error_string(load_result)
        );
        goto cleanup;
    }

    // Load the ROM into CHIP-8 memory.
    if (!chip8_load_program(&chip8, rom_data, rom_size)) {
        log_error("Unable to load ROM '%s'", argv[1]);
        goto cleanup;
    }


    // Initialize SDL.
    SDL_SetMainReady();

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_AUDIO) != 0) {
        log_error("SDL initialization failed: %s", SDL_GetError());
        goto cleanup;
    }

    sdl_initialized = true;


    // Initialize display using configured colors and scale.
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
        log_error("Display initialization failed: %s", SDL_GetError());
        goto cleanup;
    }

    display_initialized = true;


    // Initialize audio output.
    if (!audio_init()) {
        log_error("Audio initialization failed: %s", SDL_GetError());
        goto cleanup;
    }

    audio_initialized = true;


    // Initialize the high-resolution performance counter.
    Uint64 frequency = SDL_GetPerformanceFrequency();
    Uint64 previous_time = SDL_GetPerformanceCounter();

    if (frequency == 0) {
        log_error("Unable to initialize performance counter.");
        goto cleanup;
    }

    bool running = true;

    // Accumulators used to schedule CPU cycles, timers, and rendering.
    double cpu_accumulator = 0.0;
    double timer_accumulator = 0.0;
    double render_accumulator = 0.0;

    double cpu_interval = 1.0 / config.cpu.cpu_frequency;
    double timer_interval = 1.0 / config.cpu.timer_frequency;
    double render_interval = 1.0 / 60.0;

    bool audio_playing = false;


    // Main emulation loop.
    while (running && input_update(&chip8)) {

        Uint64 current_time = SDL_GetPerformanceCounter();

        // Calculate elapsed time since the previous iteration.
        double elapsed = (double)(current_time - previous_time) / frequency;
        previous_time = current_time;

        // Limit elapsed time to avoid excessive catch-up after long pauses.
        if (elapsed > 0.1) {
            elapsed = 0.1;
        }

        cpu_accumulator += elapsed;
        timer_accumulator += elapsed;
        render_accumulator += elapsed;


        // Update CHIP-8 timers at the configured frequency.
        while (timer_accumulator >= timer_interval) {
            chip8_update_timers(&chip8);
            timer_accumulator -= timer_interval;
        }


        // Synchronize audio playback with the CHIP-8 sound timer.
        if (chip8_is_sound_active(&chip8) && !audio_playing) {
            audio_start();
            audio_playing = true;
        }
        else if (!chip8_is_sound_active(&chip8) && audio_playing) {
            audio_stop();
            audio_playing = false;
        }


        // Execute CPU instructions at the configured frequency.
        if (!chip8.waiting_for_key && !chip8.waiting_for_key_release && !chip8.halted) {

            uint32_t cycles = 0;

            // Limit the number of catch-up cycles per iteration.
            while (cpu_accumulator >= cpu_interval &&
                cycles < config.cpu.max_catchup_cycles) {

                chip8_cycle(&chip8);

                cpu_accumulator -= cpu_interval;
                cycles++;

                // Stop executing instructions when the CPU enters a waiting or halted state.
                if (chip8.halted || chip8.waiting_for_key || chip8.waiting_for_key_release) {
                    break;
                }
            }

        } else {

            // Do not accumulate CPU cycles while waiting for input.
            cpu_accumulator = 0.0;
        }


        // Stop emulation if an invalid opcode was encountered.
        if (chip8.halted) {
            log_error("Emulator halted due to an invalid opcode.");
            running = false;
        }


        // Render the display at 60 Hz.
        if (render_accumulator >= render_interval) {

            display_update(&display, chip8.display);

            chip8.display_changed = false;

            // Discard accumulated rendering time to avoid unnecessary catch-up frames.
            render_accumulator = 0.0;
        }

        SDL_Delay(1);
    }


    // Set the final exit code according to the emulator state.
    exit_code = chip8.halted ? 1 : 0;


cleanup:

    // Release ROM memory.
    free(rom_data);
    rom_data = NULL;

    // Release audio resources.
    if (audio_initialized) {
        audio_stop();
        audio_close();
    }

    // Release display resources.
    if (display_initialized) {
        display_close(&display);
    }

    // Shut down SDL.
    if (sdl_initialized) {
        SDL_Quit();
    }

    return exit_code;
}
