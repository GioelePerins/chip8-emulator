
#include "rom.h"

#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Loads a ROM file into dynamically allocated memory.
 *
 * Reads the entire file and stores its contents in a dynamically
 * allocated buffer. The caller is responsible for freeing the buffer.
 *
 * @param filename Path to the ROM file.
 * @param data Pointer to the buffer that will receive the ROM data.
 * @param size Pointer to the variable that will receive the ROM size.
 * @return ROM_LOAD_OK on success, or an error code otherwise.
 */
RomLoadResult rom_load_file(const char *filename, uint8_t **data, size_t *size) {

    // Validate input arguments.
    if (filename == NULL || data == NULL || size == NULL) {
        return ROM_LOAD_INVALID_ARGUMENT;
    }

    FILE *file = NULL;
    uint8_t *buffer = NULL;
    RomLoadResult result = ROM_LOAD_OK;

    *data = NULL;
    *size = 0;

    // Open the ROM file in binary read mode.
    file = fopen(filename, "rb");

    if (!file) {
        result = ROM_LOAD_OPEN_ERROR;
        goto cleanup;
    }

    // Determine the file size.
    if (fseek(file, 0, SEEK_END) != 0) {
        result = ROM_LOAD_READ_ERROR;
        goto cleanup;
    }

    long file_size = ftell(file);

    if (file_size == -1L) {
        result = ROM_LOAD_READ_ERROR;
        goto cleanup;
    }

    // Reject empty files.
    if (file_size <= 0) {
        result = ROM_LOAD_EMPTY;
        goto cleanup;
    }

    // Return to the beginning of the file.
    if (fseek(file, 0, SEEK_SET) != 0) {
        result = ROM_LOAD_READ_ERROR;
        goto cleanup;
    }

    // Allocate memory for the ROM contents.
    if ((uintmax_t)file_size > SIZE_MAX) {
        result = ROM_LOAD_READ_ERROR;
        goto cleanup;
    }
    
    size_t rom_size = (size_t)file_size;
    buffer = malloc(rom_size);

    if (buffer == NULL) {
        result = ROM_LOAD_MEMORY_ERROR;
        goto cleanup;
    }

    // Read the entire file into the allocated buffer.
    size_t bytes_read = fread(buffer, 1, rom_size, file);

    if (bytes_read != rom_size) {
        result = ROM_LOAD_READ_ERROR;
        goto cleanup;
    }


cleanup:

    // Close the file and check for closing errors.
    if (file != NULL) {
        if (fclose(file) != 0 && result == ROM_LOAD_OK) {
            result = ROM_LOAD_CLOSE_ERROR;
        }

        file = NULL;
    }

    // Transfer ownership of the buffer to the caller on success.
    if (result == ROM_LOAD_OK) {
        *data = buffer;
        *size = rom_size;
        buffer = NULL;
    }

    // Release any buffer that was not transferred to the caller.
    free(buffer);

    return result;
}


/**
 * @brief Returns a human-readable description of a ROM loading result.
 *
 * @param result ROM loading result code.
 * @return Constant string describing the result.
 */
const char *rom_load_error_string(RomLoadResult result) {

    switch (result) {

        case ROM_LOAD_OK:
            return "ROM loaded successfully.";

        case ROM_LOAD_INVALID_ARGUMENT:
            return "Invalid arguments passed to ROM loader.";

        case ROM_LOAD_OPEN_ERROR:
            return "Unable to open ROM file.";

        case ROM_LOAD_READ_ERROR:
            return "Error while reading ROM file.";

        case ROM_LOAD_MEMORY_ERROR:
            return "Unable to allocate memory for ROM.";

        case ROM_LOAD_EMPTY:
            return "ROM file is empty.";

        case ROM_LOAD_CLOSE_ERROR:
            return "Error while closing ROM file.";

        default:
            return "Unknown ROM loading error.";
    }
}
