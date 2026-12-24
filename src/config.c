
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#include "config.h"
#include "../external/cJSON/cJSON.h"

/**
 * @brief Initializes the configuration with default values.
 *
 * @param config Pointer to the configuration structure.
 */
void config_set_defaults(Config *config) {

    if (config == NULL) {
        return;
    }

    // CPU settings
    config->cpu.cpu_frequency = 600;
    config->cpu.timer_frequency = 60;
    config->cpu.max_catchup_cycles = 10;

    // Display settings
    config->display.display_scale = 10;
    config->display.background_color.b = 0;
    config->display.background_color.r = 0;
    config->display.background_color.g = 0;

    config->display.foreground_color.b = 0xFF;
    config->display.foreground_color.r = 0xFF;
    config->display.foreground_color.g = 0xFF;

    // CHIP-8 quirks
    config->chip8.shift_uses_vy = false;
    config->chip8.load_store_increments_i = false;
    config->chip8.jump_uses_vx = false;
    config->chip8.sprite_wrapping = false;

    config->debug.trace_instructions = false;
    config->chip8.fx0a_wait_for_release = true;
}

/**
 * @brief Reads an entire file into a null-terminated buffer.
 *
 * @param path Path to the file.
 * @return Pointer to the allocated buffer, or NULL on failure.
 */
static char *read_file(const char *path) {

    FILE *file = fopen(path, "rb");

    if (file == NULL) {
        return NULL;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return NULL;
    }

    long file_size = ftell(file);

    rewind(file);

    if (file_size < 0) {
        fclose(file);
        return NULL;
    }

    char *buffer = malloc((size_t)file_size + 1);

    if (buffer == NULL) {
        fclose(file);
        return NULL;
    }

    size_t bytes_read = fread(buffer, 1, (size_t)file_size, file);

    fclose(file);

    if (bytes_read != (size_t)file_size) {
        free(buffer);
        return NULL;
    }

    buffer[bytes_read] = '\0';

    return buffer;
}

/**
 * @brief Extracts a positive integer from a JSON number.
 *
 * Values must be integral and within the uint32_t range.
 *
 * @param item JSON item to validate.
 * @param output Destination for the converted value.
 * @return true if the value is valid, false otherwise.
 */
static bool get_uint32(const cJSON *item, uint32_t *output) {

    if (!cJSON_IsNumber(item)) {
        return false;
    }

    double value = item->valuedouble;

    if (value <= 0 || value > UINT32_MAX || floor(value) != value) {
        return false;
    }

    *output = (uint32_t)value;

    return true;
}

/**
 * @brief Parses a hexadecimal RGB color from a JSON string.
 *
 * The expected format is #RRGGBB.
 *
 * @param object JSON object containing the color property.
 * @param name Name of the JSON property.
 * @param color Destination color structure.
 * @return true if the color is valid, false otherwise.
 */
static bool get_color(const cJSON *object, const char *name, Color *color) {

    if (object == NULL || name == NULL || color == NULL) {
        return false;
    }

    const cJSON *item = cJSON_GetObjectItemCaseSensitive(object, name);

    if (!cJSON_IsString(item) || item->valuestring == NULL) {
        return false;
    }

    const char *value = item->valuestring;

    if (strlen(value) != 7 || value[0] != '#') {
        return false;
    }

    unsigned int r, g, b;

    if (sscanf(value + 1, "%2x%2x%2x", &r, &g, &b) != 3) {
        return false;
    }

    for (int i = 1; i < 7; i++) {
        if (!((value[i] >= '0' && value[i] <= '9') ||
              (value[i] >= 'A' && value[i] <= 'F') ||
              (value[i] >= 'a' && value[i] <= 'f'))) {
            return false;
        }
    }

    color->r = (uint8_t)r;
    color->g = (uint8_t)g;
    color->b = (uint8_t)b;

    return true;
}

/**
 * @brief Loads emulator settings from a JSON configuration file.
 *
 * Default values are applied before parsing. Missing or invalid
 * individual settings retain their default values.
 *
 * @param config Destination configuration structure.
 * @param path Path to the JSON configuration file.
 * @return true if the file was successfully parsed, false otherwise.
 */
bool config_load(Config *config, const char *path) {

    if (config == NULL) {
        return false;
    }

    config_set_defaults(config);

    char *json_string = read_file(path);

    if (json_string == NULL) {
        return false;
    }

    cJSON *root = cJSON_Parse(json_string);

    free(json_string);

    if (root == NULL) {
        return false;
    }

    if (!cJSON_IsObject(root)) {
        cJSON_Delete(root);
        return false;
    }

    // CPU settings
    cJSON *cpu = cJSON_GetObjectItemCaseSensitive(root, "cpu");

    if (cJSON_IsObject(cpu)) {

        cJSON *frequency = cJSON_GetObjectItemCaseSensitive(cpu, "cpu_frequency");
        cJSON *timer = cJSON_GetObjectItemCaseSensitive(cpu, "timer_frequency");

        get_uint32(frequency, &config->cpu.cpu_frequency);
        get_uint32(timer, &config->cpu.timer_frequency);

        cJSON *max_catchup = cJSON_GetObjectItemCaseSensitive(cpu, "max_catchup_cycles");
        get_uint32(max_catchup, &config->cpu.max_catchup_cycles);
    }

    // Display settings
    cJSON *display = cJSON_GetObjectItemCaseSensitive(root, "display");

    if (cJSON_IsObject(display)) {

        cJSON *scale = cJSON_GetObjectItemCaseSensitive(display, "display_scale");

        get_uint32(scale, &config->display.display_scale);
        get_color(display, "background_color",
                  &config->display.background_color);

        get_color(display, "foreground_color",
                  &config->display.foreground_color);
    }

    // CHIP-8 settings
    cJSON *chip8 = cJSON_GetObjectItemCaseSensitive(root, "chip8");

    if (cJSON_IsObject(chip8)) {

        cJSON *shift = cJSON_GetObjectItemCaseSensitive(chip8, "shift_uses_vy");
        cJSON *load_store = cJSON_GetObjectItemCaseSensitive(chip8, "load_store_increments_i");
        cJSON *jump = cJSON_GetObjectItemCaseSensitive(chip8, "jump_uses_vx");
        cJSON *wrapping = cJSON_GetObjectItemCaseSensitive(chip8, "sprite_wrapping");
        cJSON *release = cJSON_GetObjectItemCaseSensitive(chip8, "fx0a_wait_for_release");

        if (cJSON_IsBool(shift)) {
            config->chip8.shift_uses_vy = cJSON_IsTrue(shift);
        }

        if (cJSON_IsBool(load_store)) {
            config->chip8.load_store_increments_i = cJSON_IsTrue(load_store);
        }

        if (cJSON_IsBool(jump)) {
            config->chip8.jump_uses_vx = cJSON_IsTrue(jump);
        }

        if (cJSON_IsBool(wrapping)) {
            config->chip8.sprite_wrapping = cJSON_IsTrue(wrapping);
        }

        if (cJSON_IsBool(release)) {
            config->chip8.fx0a_wait_for_release = cJSON_IsTrue(release);
        }
    }

    // Debug settings
    cJSON *debug = cJSON_GetObjectItemCaseSensitive(root, "debug");

    if (cJSON_IsObject(debug)) {

        cJSON *trace = cJSON_GetObjectItemCaseSensitive(debug, "trace_instructions");

        if (cJSON_IsBool(trace)) {
            config->debug.trace_instructions = cJSON_IsTrue(trace);
        }
    }

    cJSON_Delete(root);

    return true;
}
