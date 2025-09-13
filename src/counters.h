#ifndef COUNTERS_H
#define COUNTERS_H

#include "../include/riscv_headers.h"

// Counter configuration
#define MAX_COUNTER_VALUE 0xFFFFFFFF
#define BCD_MAX_DIGIT 9
#define BCD_DIGITS 4

// BCD Counter structure
typedef struct {
    uint32_t digits[BCD_DIGITS];  // BCD digits (0-9 each)
    uint32_t clock_input;         // Clock input signal
    uint32_t clear_input;         // Clear input signal
    uint32_t enable_input;        // Enable input signal
    uint32_t load_input;          // Load input signal
    uint32_t load_value[BCD_DIGITS]; // Load value
    bool carry_out;               // Carry output
    bool initialized;             // Initialization status
} bcd_counter_t;

// Binary Counter structure
typedef struct {
    uint32_t value;               // Counter value
    uint32_t max_value;           // Maximum counter value
    uint32_t clock_input;         // Clock input signal
    uint32_t clear_input;         // Clear input signal
    uint32_t enable_input;        // Enable input signal
    uint32_t load_input;          // Load input signal
    uint32_t load_value;          // Load value
    bool carry_out;               // Carry output
    bool initialized;             // Initialization status
} binary_counter_t;

// Counter Array structure (for multiple channels)
typedef struct {
    binary_counter_t counters[MAX_CHANNELS];
    uint32_t channel_count;
    uint32_t global_clear;        // Global clear signal
    uint32_t global_enable;       // Global enable signal
    bool initialized;
} counter_array_t;

// BCD Counter function prototypes
int bcd_counter_init(bcd_counter_t* counter);
int bcd_counter_reset(bcd_counter_t* counter);
int bcd_counter_increment(bcd_counter_t* counter);
int bcd_counter_decrement(bcd_counter_t* counter);
int bcd_counter_set_clock(bcd_counter_t* counter, uint32_t clock);
int bcd_counter_set_clear(bcd_counter_t* counter, uint32_t clear);
int bcd_counter_set_enable(bcd_counter_t* counter, uint32_t enable);
int bcd_counter_set_load(bcd_counter_t* counter, uint32_t load, uint32_t* value);
int bcd_counter_get_value(bcd_counter_t* counter, uint32_t* value);
int bcd_counter_get_digit(bcd_counter_t* counter, uint32_t position, uint32_t* digit);
int bcd_counter_get_carry(bcd_counter_t* counter, bool* carry);
int bcd_counter_get_status(bcd_counter_t* counter);

// Binary Counter function prototypes
int binary_counter_init(binary_counter_t* counter, uint32_t max_val);
int binary_counter_reset(binary_counter_t* counter);
int binary_counter_increment(binary_counter_t* counter);
int binary_counter_decrement(binary_counter_t* counter);
int binary_counter_set_clock(binary_counter_t* counter, uint32_t clock);
int binary_counter_set_clear(binary_counter_t* counter, uint32_t clear);
int binary_counter_set_enable(binary_counter_t* counter, uint32_t enable);
int binary_counter_set_load(binary_counter_t* counter, uint32_t load, uint32_t value);
int binary_counter_get_value(binary_counter_t* counter, uint32_t* value);
int binary_counter_get_carry(binary_counter_t* counter, bool* carry);
int binary_counter_get_status(binary_counter_t* counter);

// Counter Array function prototypes
int counter_array_init(counter_array_t* array, uint32_t channel_count);
int counter_array_reset(counter_array_t* array);
int counter_array_increment(counter_array_t* array, uint32_t channel);
int counter_array_set_clock(counter_array_t* array, uint32_t channel, uint32_t clock);
int counter_array_set_clear(counter_array_t* array, uint32_t channel, uint32_t clear);
int counter_array_set_enable(counter_array_t* array, uint32_t channel, uint32_t enable);
int counter_array_get_value(counter_array_t* array, uint32_t channel, uint32_t* value);
int counter_array_get_all_values(counter_array_t* array, uint32_t* values);
int counter_array_global_clear(counter_array_t* array);
int counter_array_global_enable(counter_array_t* array, uint32_t enable);

// Utility functions
uint32_t bcd_to_binary(uint32_t* bcd_digits, uint32_t digit_count);
int binary_to_bcd(uint32_t binary_value, uint32_t* bcd_digits, uint32_t digit_count);
bool is_valid_bcd_digit(uint32_t digit);
bool is_valid_bcd_number(uint32_t* digits, uint32_t count);

#endif // COUNTERS_H
