#ifndef ROM_H
#define ROM_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool rom_load_file(const char *filename, uint8_t **data, size_t *size);

#endif