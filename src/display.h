#ifndef DISPLAY_H
#define DISPLAY_H

#include <SDL2/SDL.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
} Display;

bool display_init(Display *display, uint32_t scale);
void display_update(Display *display, const uint8_t *pixels);
void display_close(Display *display);
bool display_poll_events(void);

#endif