#include <limits.h>

#include "display.h"

#define CHIP8_WIDTH 64
#define CHIP8_HEIGHT 32

void display_close(Display *display);


bool display_init(Display *display, uint32_t scale, SDL_Color background_color, SDL_Color foreground_color) {

    if (!display || scale == 0 || scale > (uint32_t)INT_MAX / CHIP8_HEIGHT  || scale > (uint32_t)INT_MAX / CHIP8_WIDTH) {
        return false;
    }

    display->window = NULL;
    display->renderer = NULL;
    display->texture = NULL;

    display->background_color = background_color;
    display->foreground_color = foreground_color;

    // Create window
    display->window = SDL_CreateWindow(
        "CHIP-8 Emulator",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        CHIP8_WIDTH * scale,
        CHIP8_HEIGHT * scale,
        0
    );

    if (!display->window) {
        // SDL_Quit();
        return false;
    }

    // Create renderer
    display->renderer = SDL_CreateRenderer(
        display->window,
        -1,
        SDL_RENDERER_ACCELERATED
    );

    if (!display->renderer) {
        // SDL_DestroyWindow(display->window);
        // display->window = NULL;

        display_close(display);

        // SDL_Quit();
        return false;
    }

    // Create texture
    display->texture = SDL_CreateTexture(
        display->renderer,
        SDL_PIXELFORMAT_RGBA32,
        SDL_TEXTUREACCESS_STREAMING,
        CHIP8_WIDTH,
        CHIP8_HEIGHT
    );

    if (!display->texture) {
        // SDL_DestroyRenderer(display->renderer);
        // SDL_DestroyWindow(display->window);

        // display->renderer = NULL;
        // display->window = NULL;
        display_close(display);


        // SDL_Quit();
        return false;
    }

    return true;
}


void display_update(Display *display, const uint8_t *pixels) {

    if (display == NULL || pixels == NULL ||
        display->renderer == NULL || display->texture == NULL) {
        return;
    }

    SDL_Color framebuffer[CHIP8_WIDTH * CHIP8_HEIGHT];

    // Convert CHIP-8 framebuffer to RGBA
    for (int i = 0; i < CHIP8_WIDTH * CHIP8_HEIGHT; i++) {
        framebuffer[i] = pixels[i]
            ? display->foreground_color
            : display->background_color;

        framebuffer[i].a = 255;
    }

    // Update texture
    SDL_UpdateTexture(
        display->texture,
        NULL,
        framebuffer,
        CHIP8_WIDTH * sizeof(SDL_Color)
    );

    // Clear renderer
    SDL_SetRenderDrawColor(
        display->renderer,
        display->background_color.r,
        display->background_color.g,
        display->background_color.b,
        255
    );

    SDL_RenderClear(display->renderer);

    // Copy texture to renderer
    SDL_RenderCopy(
        display->renderer,
        display->texture,
        NULL,
        NULL
    );

    // Present frame
    SDL_RenderPresent(display->renderer);
}


void display_close(Display *display) {

    if (display->texture) {
        SDL_DestroyTexture(display->texture);
        display->texture = NULL;
    }

    if (display->renderer) {
        SDL_DestroyRenderer(display->renderer);
        display->renderer = NULL;
    }

    if (display->window) {
        SDL_DestroyWindow(display->window);
        display->window = NULL;
    }

    // SDL_Quit();
}

