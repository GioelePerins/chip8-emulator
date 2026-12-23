#include "rom.h"

#include <stdio.h>
#include <stdlib.h>

bool rom_load_file(const char *filename, uint8_t **data, size_t *size) {
    if (filename == NULL || data == NULL || size == NULL) {
        return false;
    }

    *data = NULL;
    *size = 0;

    FILE* file = fopen(filename, "rb");

    if (!file) {
        return false;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return false;
    }

    long file_size = ftell(file);

    if (file_size == -1L || file_size <= 0) {
        fclose(file);
        return false;
    }

    if (fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        return false;
    }

    size_t rom_size = (size_t)file_size;
    uint8_t *buffer = malloc(rom_size);

    if (buffer == NULL) {
        fclose(file);
        return false;
    }

    size_t bytes_read = fread(buffer, 1, rom_size, file);

    if (bytes_read != rom_size) {
        
        fclose(file);
        free(buffer);
        buffer = NULL;
        return false;
    }

    if (fclose(file) != 0) {
        free(buffer);
        buffer = NULL;
        return false;
    }

    *data = buffer;
    *size = rom_size;

    return true;
    
}
