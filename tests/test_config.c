#include <stdio.h>
#include <assert.h>

#include "../src/config.h"

void test_partial_config(void) {

    Config config;

    assert(config_load(&config, "tests/config_partial.json"));

    // CPU
    assert(config.cpu.cpu_frequency == 900);
    assert(config.cpu.timer_frequency == 60);
    assert(config.cpu.max_catchup_cycles == 10);

    // Display
    assert(config.display.display_scale == 10);

    // CHIP-8
    assert(config.chip8.shift_uses_vy == true);
    assert(config.chip8.load_store_increments_i == false);
    assert(config.chip8.jump_uses_vx == false);
}

void test_invalid_values(void) {

    Config config;

    assert(config_load(&config, "tests/config_invalid_values.json"));

    // Invalid numeric values must retain defaults
    assert(config.cpu.cpu_frequency == 600);
    assert(config.cpu.timer_frequency == 60);
    assert(config.cpu.max_catchup_cycles == 10);
    assert(config.display.display_scale == 10);

    // Invalid boolean values must retain defaults
    assert(config.chip8.shift_uses_vy == false);
    assert(config.chip8.load_store_increments_i == false);

    // Valid boolean value must be loaded
    assert(config.chip8.jump_uses_vx == true);
}

void test_missing_file(void) {

    Config config;

    assert(!config_load(&config, "tests/nonexistent.json"));

    // Configuration must retain default values
    assert(config.cpu.cpu_frequency == 600);
    assert(config.cpu.timer_frequency == 60);
    assert(config.cpu.max_catchup_cycles == 10);
    assert(config.display.display_scale == 10);

    assert(config.chip8.shift_uses_vy == false);
    assert(config.chip8.load_store_increments_i == false);
    assert(config.chip8.jump_uses_vx == false);
}

void test_malformed_json(void) {

    Config config;

    assert(!config_load(&config, "tests/config_malformed.json"));

    // Configuration must retain default values
    assert(config.cpu.cpu_frequency == 600);
    assert(config.cpu.timer_frequency == 60);
    assert(config.cpu.max_catchup_cycles == 10);
    assert(config.display.display_scale == 10);
}

int main(void) {

    Config config;

    assert(config_load(&config, "tests/config_full.json"));

    assert(config.cpu.cpu_frequency == 800);
    assert(config.cpu.timer_frequency == 60);
    assert(config.cpu.max_catchup_cycles == 20);

    assert(config.display.display_scale == 15);

    assert(config.chip8.shift_uses_vy == true);
    assert(config.chip8.load_store_increments_i == false);
    assert(config.chip8.jump_uses_vx == true);

    test_partial_config();
    test_invalid_values();
    test_missing_file();
    test_malformed_json();

    printf("All configuration tests passed!\n");


    return 0;
}