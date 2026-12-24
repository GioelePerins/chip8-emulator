
#ifndef ROM_H
#define ROM_H

#include <stddef.h>
#include <stdint.h>

/**
 * @brief Result codes returned by the ROM loading functions.
 */
typedef enum {
    ROM_LOAD_OK,                /**< ROM loaded successfully. */
    ROM_LOAD_INVALID_ARGUMENT,  /**< One or more arguments are invalid. */
    ROM_LOAD_OPEN_ERROR,        /**< Unable to open the ROM file. */
    ROM_LOAD_READ_ERROR,        /**< Error while reading the ROM file. */
    ROM_LOAD_MEMORY_ERROR,      /**< Unable to allocate memory for the ROM. */
    ROM_LOAD_EMPTY,             /**< ROM file is empty. */
    ROM_LOAD_CLOSE_ERROR        /**< Error while closing the ROM file. */
} RomLoadResult;

/**
 * @brief Loads a ROM file into dynamically allocated memory.
 *
 * The caller is responsible for freeing the allocated memory.
 *
 * @param filename Path to the ROM file.
 * @param data Pointer to the buffer that will receive the ROM data.
 * @param size Pointer to the variable that will receive the ROM size.
 * @return ROM_LOAD_OK on success, or an error code otherwise.
 */
RomLoadResult rom_load_file(const char *filename, uint8_t **data, size_t *size);

/**
 * @brief Returns a human-readable description of a ROM loading result.
 *
 * @param result ROM loading result code.
 * @return Constant string describing the result.
 */
const char *rom_load_error_string(RomLoadResult result);

#endif
