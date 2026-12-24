
#include <limits.h>

#include "display.h"

#define CHIP8_WIDTH 64
#define CHIP8_HEIGHT 32

/**
 * @brief Initializes the SDL display.
 *
 * Creates the window, renderer, and streaming texture.
 *
 * @param display Pointer to the display structure.
 * @param scale Window scaling factor.
 * @param background_color Color used for inactive pixels.
 * @param foreground_color Color used for active pixels.
 * @return true if initialization succeeds, false otherwise.
 */
bool display_init(Display *display, uint32_t scale, SDL_Color background_color, SDL_Color foreground_color) {

    if (!display || scale == 0 || scale > (uint32_t)INT_MAX / CHIP8_HEIGHT || scale > (uint32_t)INT_MAX / CHIP8_WIDTH) {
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
        return false;
    }

    // Create renderer
    display->renderer = SDL_CreateRenderer(
        display->window,
        -1,
        SDL_RENDERER_ACCELERATED
    );

    if (!display->renderer) {
        display_close(display);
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
        display_close(display);
        return false;
    }

    return true;
}

/**
 * @brief Updates the display using the CHIP-8 framebuffer.
 *
 * Converts the monochrome framebuffer into colored pixels,
 * updates the SDL texture, and presents the resulting frame.
 *
 * @param display Pointer to the initialized display structure.
 * @param pixels Pointer to the 64x32 CHIP-8 framebuffer.
 */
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

/**
 * @brief Releases all SDL resources owned by the display.
 *
 * Destroys the texture, renderer, and window, if initialized.
 *
 * @param display Pointer to the display structure.
 */
void display_close(Display *display) {

    if (display == NULL) {
        return;
    }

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
}
