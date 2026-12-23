
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "../src/rom.h"

#define TEST_FILE "tests/temp_rom_test.ch8"
#define EMPTY_FILE "tests/temp_rom_empty.ch8"
#define MISSING_FILE "tests/temp_rom_missing.ch8"

static int tests_passed = 0;
static int tests_failed = 0;

/* ---------- Test utilities ---------- */

static void print_test_result(const char *name, bool passed) {
    if (passed) {
        printf("\033[1;32m[PASS]\033[0m %s\n", name);
        tests_passed++;
    } else {
        printf("\033[1;31m[FAIL]\033[0m %s\n", name);
        tests_failed++;
    }
}

static bool create_test_file(const char *filename,
                             const uint8_t *data,
                             size_t size) {
    FILE *file = fopen(filename, "wb");

    if (file == NULL) {
        return false;
    }

    bool success = fwrite(data, 1, size, file) == size;

    if (fclose(file) != 0) {
        success = false;
    }

    return success;
}

/* ---------- ROM loader tests ---------- */

static void test_load_valid_rom(void) {
    const uint8_t expected[] = {0xAA, 0xBB, 0xCC};

    uint8_t *data = NULL;
    size_t size = 0;

    bool setup_ok = create_test_file(TEST_FILE, expected, sizeof(expected));

    if (!setup_ok) {
        print_test_result("Load valid ROM", false);
        return;
    }

    RomLoadResult result = rom_load_file(TEST_FILE, &data, &size);

    bool passed =
        result == ROM_LOAD_OK &&
        data != NULL &&
        size == sizeof(expected) &&
        memcmp(data, expected, sizeof(expected)) == 0;

    print_test_result("Load valid ROM", passed);

    free(data);
    remove(TEST_FILE);
}

static void test_load_missing_rom(void) {
    uint8_t *data = NULL;
    size_t size = 0;

    remove(MISSING_FILE);

    RomLoadResult result = rom_load_file(MISSING_FILE, &data, &size);

    bool passed =
        result == ROM_LOAD_OPEN_ERROR &&
        data == NULL &&
        size == 0;

    print_test_result("Load missing ROM", passed);

    free(data);
}

static void test_load_empty_rom(void) {
    uint8_t *data = NULL;
    size_t size = 0;

    if (!create_test_file(EMPTY_FILE, NULL, 0)) {
        print_test_result("Load empty ROM", false);
        return;
    }

    RomLoadResult result = rom_load_file(EMPTY_FILE, &data, &size);

    bool passed =
        result == ROM_LOAD_EMPTY &&
        data == NULL &&
        size == 0;

    print_test_result("Load empty ROM", passed);

    free(data);
    remove(EMPTY_FILE);
}

static void test_invalid_arguments(void) {
    uint8_t *data = NULL;
    size_t size = 0;

    bool passed = true;

    passed &= rom_load_file(NULL, &data, &size) ==
              ROM_LOAD_INVALID_ARGUMENT;

    passed &= rom_load_file(TEST_FILE, NULL, &size) ==
              ROM_LOAD_INVALID_ARGUMENT;

    passed &= rom_load_file(TEST_FILE, &data, NULL) ==
              ROM_LOAD_INVALID_ARGUMENT;

    print_test_result("Invalid arguments", passed);

    free(data);
}

static void test_error_strings(void) {
    bool passed =
        rom_load_error_string(ROM_LOAD_OK) != NULL &&
        rom_load_error_string(ROM_LOAD_INVALID_ARGUMENT) != NULL &&
        rom_load_error_string(ROM_LOAD_OPEN_ERROR) != NULL &&
        rom_load_error_string(ROM_LOAD_READ_ERROR) != NULL &&
        rom_load_error_string(ROM_LOAD_MEMORY_ERROR) != NULL &&
        rom_load_error_string(ROM_LOAD_EMPTY) != NULL &&
        rom_load_error_string(ROM_LOAD_CLOSE_ERROR) != NULL;

    print_test_result("ROM error strings", passed);
}

/* ---------- Test runner ---------- */

int main(void) {
    printf("\n");
    printf("====================================\n");
    printf("          ROM LOADER TESTS          \n");
    printf("====================================\n\n");

    test_load_valid_rom();
    test_load_missing_rom();
    test_load_empty_rom();
    test_invalid_arguments();
    test_error_strings();

    printf("\n====================================\n");
    printf("              SUMMARY               \n");
    printf("====================================\n");

    printf("\033[1;32mPassed: %d\033[0m\n", tests_passed);
    printf("\033[1;31mFailed: %d\033[0m\n", tests_failed);
    printf("Total:  %d\n\n", tests_passed + tests_failed);

    return tests_failed == 0 ? 0 : 1;
}
