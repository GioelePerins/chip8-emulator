#ifndef ROM_H
#define ROM_H

#include <stddef.h>
#include <stdint.h>

typedef enum {
    ROM_LOAD_OK,
    ROM_LOAD_INVALID_ARGUMENT,
    ROM_LOAD_OPEN_ERROR,
    ROM_LOAD_READ_ERROR,
    ROM_LOAD_MEMORY_ERROR,
    ROM_LOAD_EMPTY,
    ROM_LOAD_CLOSE_ERROR
} RomLoadResult;

RomLoadResult rom_load_file(const char *filename, uint8_t **data, size_t *size);

const char *rom_load_error_string(RomLoadResult result);

#endif