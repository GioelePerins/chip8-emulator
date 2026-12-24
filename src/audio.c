
#include "audio.h"

#include <SDL2/SDL.h>
#include <stdint.h>

#define AUDIO_FREQUENCY 44100
#define AUDIO_AMPLITUDE 8000
#define SOUND_FREQUENCY 440

static SDL_AudioDeviceID audio_device = 0;
static uint32_t audio_phase = 0;

/**
 * @brief Generates audio samples for the SDL audio device.
 *
 * @param userdata User-defined callback data.
 * @param stream Output audio buffer.
 * @param length Buffer size in bytes.
 */
static void audio_callback(void *userdata, Uint8 *stream, int length);

/**
 * @brief Initializes the SDL audio device.
 *
 * Configures a mono audio stream using signed 16-bit samples.
 *
 * @return true if initialization succeeds, false otherwise.
 */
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

/**
 * @brief Generates a square wave for the audio device.
 *
 * Produces a 440 Hz tone using the configured sample rate
 * and amplitude.
 *
 * @param userdata User-defined callback data.
 * @param stream Output audio buffer.
 * @param length Buffer size in bytes.
 */
static void audio_callback(void *userdata, Uint8 *stream, int length) {
    (void)userdata;

    int16_t *samples = (int16_t *)stream;
    int sample_count = length / sizeof(int16_t);

    for (int i = 0; i < sample_count; i++) {

        samples[i] = audio_phase < AUDIO_FREQUENCY / 2
            ? AUDIO_AMPLITUDE
            : -AUDIO_AMPLITUDE;

        audio_phase += SOUND_FREQUENCY;

        if (audio_phase >= AUDIO_FREQUENCY) {
            audio_phase -= AUDIO_FREQUENCY;
        }
    }
}

/**
 * @brief Starts audio playback.
 *
 * Unpauses the SDL audio device if initialized.
 */
void audio_start(void) {
    if (audio_device == 0) {
        return;
    }

    SDL_PauseAudioDevice(audio_device, 0);
}

/**
 * @brief Pauses audio playback.
 *
 * Does nothing if the audio device is not initialized.
 */
void audio_stop(void) {
    if (audio_device == 0) {
        return;
    }

    SDL_PauseAudioDevice(audio_device, 1);
}

/**
 * @brief Closes the audio device and releases its resources.
 */
void audio_close(void) {
    if (audio_device != 0) {
        SDL_CloseAudioDevice(audio_device);
        audio_device = 0;
    }
}
