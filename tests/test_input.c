#define SDL_MAIN_HANDLED

#include <stdio.h>
#include <assert.h>
#include <string.h>

#include "../src/input.h"
#include "../src/chip8.h"

void test_input_map_key(void) {
    assert(input_map_key(SDLK_1) == 0x1);
    assert(input_map_key(SDLK_2) == 0x2);
    assert(input_map_key(SDLK_3) == 0x3);
    assert(input_map_key(SDLK_4) == 0xC);

    assert(input_map_key(SDLK_q) == 0x4);
    assert(input_map_key(SDLK_w) == 0x5);
    assert(input_map_key(SDLK_e) == 0x6);
    assert(input_map_key(SDLK_r) == 0xD);

    assert(input_map_key(SDLK_a) == 0x7);
    assert(input_map_key(SDLK_s) == 0x8);
    assert(input_map_key(SDLK_d) == 0x9);
    assert(input_map_key(SDLK_f) == 0xE);

    assert(input_map_key(SDLK_z) == 0xA);
    assert(input_map_key(SDLK_x) == 0x0);
    assert(input_map_key(SDLK_c) == 0xB);
    assert(input_map_key(SDLK_v) == 0xF);

    assert(input_map_key(SDLK_SPACE) == 0xFF);

    printf("test_input_map_key: PASSED\n");
}

/*void test_input_keydown(void) {
    Chip8 chip8 = {0};

    SDL_Event event = {0};
    event.type = SDL_KEYDOWN;
    event.key.keysym.sym = SDLK_1;

    assert(SDL_PushEvent(&event) == 1);

    assert(input_update(&chip8) == true);
    assert(chip8.keys[0x1] == 1);

    printf("test_input_keydown: PASSED\n");
}*/

void test_input_keydown(void) {
    Chip8 chip8 = {0};

    SDL_Event event = {0};
    event.type = SDL_KEYDOWN;
    event.key.keysym.sym = SDLK_1;
    event.key.repeat = 0;

    int pushed = SDL_PushEvent(&event);

    printf("Push result: %d\n", pushed);

    bool result = input_update(&chip8);

    printf("Input result: %d\n", result);
    printf("Key state: %d\n", chip8.keys[0x1]);

    assert(pushed == 1);
    assert(result == true);
    assert(chip8.keys[0x1] == 1);

    printf("test_input_keydown: PASSED\n");
}

void test_input_keyup(void) {
    Chip8 chip8 = {0};

    chip8.keys[0x1] = 1;

    SDL_Event event = {0};
    event.type = SDL_KEYUP;
    event.key.keysym.sym = SDLK_1;

    assert(SDL_PushEvent(&event) == 1);

    assert(input_update(&chip8) == true);
    assert(chip8.keys[0x1] == 0);

    printf("test_input_keyup: PASSED\n");
}

void test_input_unmapped_key(void) {
    Chip8 chip8 = {0};

    SDL_Event event = {0};
    event.type = SDL_KEYDOWN;
    event.key.keysym.sym = SDLK_SPACE;

    assert(SDL_PushEvent(&event) == 1);

    assert(input_update(&chip8) == true);

    for (int i = 0; i < 16; i++) {
        assert(chip8.keys[i] == 0);
    }

    printf("test_input_unmapped_key: PASSED\n");
}

void test_input_quit(void) {
    Chip8 chip8 = {0};

    SDL_Event event = {0};
    event.type = SDL_QUIT;

    assert(SDL_PushEvent(&event) == 1);

    assert(input_update(&chip8) == false);

    printf("test_input_quit: PASSED\n");
}

void test_input_no_events(void) {
    Chip8 chip8 = {0};

    SDL_FlushEvents(SDL_FIRSTEVENT, SDL_LASTEVENT);

    assert(input_update(&chip8) == true);

    printf("test_input_no_events: PASSED\n");
}

int main(void) {
    SDL_SetMainReady();

    assert(SDL_Init(SDL_INIT_EVENTS) == 0);

    test_input_map_key();
    test_input_keydown();
    test_input_keyup();
    test_input_unmapped_key();
    test_input_quit();
    test_input_no_events();

    SDL_Quit();

    printf("\nAll input tests passed!\n");

    return 0;
}