#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>

/**
 * @brief Initializes the SDL audio device.
 *
 * @return true if initialization succeeds, false otherwise.
 */
bool audio_init(void);

/**
 * @brief Starts audio playback.
 */
void audio_start(void);

/**
 * @brief Stops audio playback.
 */
void audio_stop(void);

/**
 * @brief Closes the audio device and releases resources.
 */
void audio_close(void);

#endif