#ifndef DISPLAY_H
#define DISPLAY_H

#include <SDL2/SDL.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;

    SDL_Color background_color;
    SDL_Color foreground_color;
} Display;

bool display_init(Display *display, uint32_t scale, SDL_Color background_color, SDL_Color foreground_color);
void display_update(Display *display, const uint8_t *pixels);
void display_close(Display *display);
bool display_poll_events(void);

#endif