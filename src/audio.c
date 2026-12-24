#include "audio.h"

#include <SDL2/SDL.h>
#include <stdint.h>

#define AUDIO_FREQUENCY 44100
#define AUDIO_AMPLITUDE 8000
#define SOUND_FREQUENCY 440

static SDL_AudioDeviceID audio_device = 0;
static uint32_t audio_phase = 0;

static void audio_callback(void *userdata, Uint8 *stream, int length);

bool audio_init(void) {

    if (audio_device != 0) {
        return true;
    }

    SDL_AudioSpec desired = {0};

    desired.freq = AUDIO_FREQUENCY;
    desired.format = AUDIO_S16SYS;
    desired.channels = 1;
    desired.samples = 1024;
    desired.callback = audio_callback;
    desired.userdata = NULL;

    audio_device = SDL_OpenAudioDevice(NULL, 0, &desired, NULL, 0);

    if (audio_device == 0) {
        return false;
    }

    return true;
}

static void audio_callback(void *userdata, Uint8 *stream, int length) {
    (void)userdata;
    int16_t *samples = (int16_t *)stream;
    int sample_count = length / sizeof(int16_t);

    for(int i = 0; i < sample_count; i++) {

        samples[i] = audio_phase < AUDIO_FREQUENCY / 2 ? AUDIO_AMPLITUDE : -AUDIO_AMPLITUDE;

        audio_phase += SOUND_FREQUENCY;

        if (audio_phase >= AUDIO_FREQUENCY) audio_phase -= AUDIO_FREQUENCY;
    
    }
}

void audio_start() {
    if (audio_device == 0) {
        return;
    }

    SDL_PauseAudioDevice(audio_device, 0);
}

void audio_stop() {
    if (audio_device == 0) {
        return;
    }

    SDL_PauseAudioDevice(audio_device, 1);
}

void audio_close() {
    if (audio_device != 0) {
        SDL_CloseAudioDevice(audio_device);
        audio_device = 0;
    }
}


