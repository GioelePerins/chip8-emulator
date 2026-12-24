#define SDL_MAIN_HANDLED

#include <stdio.h>
#include <assert.h>
#include <stdint.h>
#include "../src/display.h"

SDL_Color background_color = {
       0,
        0,
        0,
        255
    };

SDL_Color foreground_color = {
        0,
        0,
        0,
        255
};

void test_display_init(void) {
    Display display;

    assert(display_init(&display, 1, background_color, foreground_color) == true);

    assert(display.window != NULL);
    assert(display.renderer != NULL);
    assert(display.texture != NULL);

    display_close(&display);

    printf("test_display_init: PASSED\n");
}

void test_display_update(void) {
    Display display;

    assert(display_init(&display, 1, background_color, foreground_color) == true);

    uint8_t pixels[64 * 32] = {0};

    // Draw a simple pattern
    pixels[0] = 1;
    pixels[1] = 1;
    pixels[64] = 1;
    pixels[65] = 1;

    display_update(&display, pixels);

    display_close(&display);

    printf("test_display_update: PASSED\n");
}

void test_display_close(void) {
    Display display;

    assert(display_init(&display, 1, background_color, foreground_color) == true);

    display_close(&display);

    assert(display.window == NULL);
    assert(display.renderer == NULL);
    assert(display.texture == NULL);

    printf("test_display_close: PASSED\n");
}

int main(void) {

    SDL_SetMainReady();

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
        fprintf(stderr, "SDL initialization failed: %s\n", SDL_GetError());
        return 1;
    }

    test_display_init();
    test_display_update();
    test_display_close();

    SDL_Quit();

    printf("\nAll display tests passed!\n");

    return 0;
}