#include "rom.h"

#include <stdio.h>
#include <stdlib.h>

RomLoadResult rom_load_file(const char *filename, uint8_t **data, size_t *size) {
    if (filename == NULL || data == NULL || size == NULL) {
        return ROM_LOAD_INVALID_ARGUMENT;
    }

    FILE *file = NULL;
    uint8_t *buffer = NULL;
    RomLoadResult result = ROM_LOAD_OK;
    *data = NULL;
    *size = 0;

    file = fopen(filename, "rb");

    if (!file) {
        result = ROM_LOAD_OPEN_ERROR;
        goto cleanup;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        result = ROM_LOAD_READ_ERROR;
        goto cleanup;
    }

    long file_size = ftell(file);

    if (file_size == -1L) {
        result = ROM_LOAD_READ_ERROR;
        goto cleanup;

    }

    if (file_size <= 0) {
        result = ROM_LOAD_EMPTY;
        goto cleanup;

    }

    if (fseek(file, 0, SEEK_SET) != 0) {
        result = ROM_LOAD_READ_ERROR;
        goto cleanup;
    }

    size_t rom_size = (size_t)file_size;
    buffer = malloc(rom_size);

    if (buffer == NULL) {
        
        result = ROM_LOAD_MEMORY_ERROR;
        goto cleanup;

    }

    size_t bytes_read = fread(buffer, 1, rom_size, file);

    if (bytes_read != rom_size) {
        
        
        result = ROM_LOAD_READ_ERROR;
        goto cleanup;

    }


    cleanup:
    if (file != NULL) {
        if (fclose(file) != 0 && result == ROM_LOAD_OK) {
            result = ROM_LOAD_CLOSE_ERROR;
        }
        file = NULL;
    }

    if (result == ROM_LOAD_OK) {
        *data = buffer;
        *size = rom_size;
        buffer = NULL;

    }

    free(buffer);

    return result;
    
}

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

