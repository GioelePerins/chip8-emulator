
#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief CPU execution settings.
 */
typedef struct {
    /** Number of CHIP-8 instructions executed per second. */
    uint32_t cpu_frequency;

    /** Frequency at which the delay and sound timers are updated (Hz). */
    uint32_t timer_frequency;

    /** Maximum number of CPU cycles processed in a single update. */
    uint32_t max_catchup_cycles;
} CpuConfig;

/**
 * @brief RGB color representation.
 */
typedef struct {
    uint8_t r; /**< Red component (0-255). */
    uint8_t g; /**< Green component (0-255). */
    uint8_t b; /**< Blue component (0-255). */
} Color;

/**
 * @brief Display configuration.
 */
typedef struct {
    /** Window scaling factor relative to the original 64x32 resolution. */
    uint32_t display_scale;

    /** Background color of the display. */
    Color background_color;

    /** Color used for illuminated pixels. */
    Color foreground_color;
} DisplayConfig;

/**
 * @brief CHIP-8 interpreter behavior settings.
 *
 * These options control differences between CHIP-8 interpreter implementations.
 */
typedef struct {
    /** If true, shift instructions use VY as the source register instead of VX. */
    bool shift_uses_vy;

    /** If true, FX55 and FX65 increment I after accessing memory. */
    bool load_store_increments_i;

    /** If true, BNNN jumps to NNN + VX instead of NNN + V0. */
    bool jump_uses_vx;

    /** If true, sprites wrap around display boundaries instead of being clipped. */
    bool sprite_wrapping;

    /** If true, FX0A waits for the pressed key to be released. */
    bool fx0a_wait_for_release;
} Chip8Config;

/**
 * @brief Debug configuration.
 */
typedef struct {
    /** If true, prints every executed CHIP-8 instruction. */
    bool trace_instructions;
} DebugConfig;

/**
 * @brief Complete emulator configuration.
 */
typedef struct {
    CpuConfig cpu;
    DisplayConfig display;
    Chip8Config chip8;
    DebugConfig debug;
} Config;

/**
 * @brief Initializes the configuration with default values.
 *
 * @param config Pointer to the configuration structure.
 */
void config_set_defaults(Config *config);

/**
 * @brief Loads emulator settings from a JSON configuration file.
 *
 * Missing or invalid settings retain their default values.
 *
 * @param config Pointer to the configuration structure.
 * @param path Path to the JSON configuration file.
 * @return true if the configuration file was loaded successfully, false otherwise.
 */
bool config_load(Config *config, const char *path);

#endif
