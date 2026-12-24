
#ifndef DISPLAY_H
#define DISPLAY_H

#include <SDL2/SDL.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Holds the SDL resources and colors used by the display.
 */
typedef struct {
    SDL_Window *window;       /**< SDL window. */
    SDL_Renderer *renderer;   /**< SDL renderer. */
    SDL_Texture *texture;    /**< Texture used to display the CHIP-8 framebuffer. */

    SDL_Color background_color; /**< Color used for inactive pixels. */
    SDL_Color foreground_color; /**< Color used for active pixels. */
} Display;

/**
 * @brief Initializes the SDL display resources.
 *
 * Creates the window, renderer, and texture using the specified scale
 * and colors.
 *
 * @param display Pointer to the display structure.
 * @param scale Window scaling factor.
 * @param background_color Color used for inactive pixels.
 * @param foreground_color Color used for active pixels.
 * @return true if initialization succeeds, false otherwise.
 */
bool display_init(Display *display, uint32_t scale, SDL_Color background_color, SDL_Color foreground_color);

/**
 * @brief Updates the display using the CHIP-8 framebuffer.
 *
 * @param display Pointer to the initialized display structure.
 * @param pixels Pointer to the 64x32 framebuffer.
 */
void display_update(Display *display, const uint8_t *pixels);

/**
 * @brief Releases all SDL resources owned by the display.
 *
 * @param display Pointer to the display structure.
 */
void display_close(Display *display);

#endif
