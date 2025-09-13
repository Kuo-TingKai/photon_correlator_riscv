#ifndef TEST_VECTORS_H
#define TEST_VECTORS_H

#include "../include/riscv_headers.h"

// Test vector definitions for photon correlator simulation

// PMT input test vectors (simulating photon detection events)
#define PMT_TEST_VECTORS_COUNT 20
static const uint32_t pmt_test_vectors[PMT_TEST_VECTORS_COUNT] = {
    1, 0, 0, 1, 0, 1, 1, 0, 0, 1,  // Random photon events
    0, 1, 0, 0, 1, 1, 0, 1, 0, 0   // More random events
};

// Start signal test vectors
#define START_TEST_VECTORS_COUNT 10
static const uint32_t start_test_vectors[START_TEST_VECTORS_COUNT] = {
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0   // Start only at beginning
};

// Clock frequency test vectors
#define CLOCK_TEST_VECTORS_COUNT 4
static const uint32_t clock_test_vectors[CLOCK_TEST_VECTORS_COUNT] = {
    CLOCK_1KHZ,    // 1 kHz
    CLOCK_10KHZ,   // 10 kHz
    CLOCK_100KHZ,  // 100 kHz
    CLOCK_1MHZ     // 1 MHz
};

// Shift register test data
#define SHIFT_REG_TEST_DATA_COUNT 8
static const uint32_t shift_reg_test_data[SHIFT_REG_TEST_DATA_COUNT] = {
    1, 0, 1, 0, 1, 1, 0, 0
};

// BCD counter test values
#define BCD_TEST_VALUES_COUNT 5
static const uint32_t bcd_test_values[BCD_TEST_VALUES_COUNT] = {
    0, 1234, 5678, 9999, 0  // Test various BCD values
};

// Binary counter test values
#define BINARY_TEST_VALUES_COUNT 5
static const uint32_t binary_test_values[BINARY_TEST_VALUES_COUNT] = {
    0, 100, 1000, 10000, 0  // Test various binary values
};

// Correlation test patterns
#define CORRELATION_TEST_PATTERNS_COUNT 4
static const uint32_t correlation_test_patterns[CORRELATION_TEST_PATTERNS_COUNT][MAX_CHANNELS] = {
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0},  // Alternating pattern
    {1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0},  // 2-bit pattern
    {1, 1, 1, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 1, 1, 0},  // 3-bit pattern
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}   // All zeros
};

// Timing test sequences
#define TIMING_TEST_SEQUENCES_COUNT 3
static const uint32_t timing_test_sequences[TIMING_TEST_SEQUENCES_COUNT][10] = {
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0},  // Single pulse
    {1, 1, 0, 0, 1, 1, 0, 0, 1, 1},  // Double pulse pattern
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 0}   // Alternating pattern
};

// Control state test sequence
#define CONTROL_STATE_TEST_SEQUENCE_COUNT 6
static const uint32_t control_state_test_sequence[CONTROL_STATE_TEST_SEQUENCE_COUNT] = {
    CONTROL_STATE_IDLE,
    CONTROL_STATE_START,
    CONTROL_STATE_RUNNING,
    CONTROL_STATE_DELAY,
    CONTROL_STATE_READ,
    CONTROL_STATE_STOP
};

// Error test cases
#define ERROR_TEST_CASES_COUNT 5
static const int error_test_cases[ERROR_TEST_CASES_COUNT] = {
    CORRELATOR_ERROR_INVALID_PARAM,
    CORRELATOR_ERROR_TIMEOUT,
    CORRELATOR_ERROR_OVERFLOW,
    CORRELATOR_SUCCESS,
    CORRELATOR_ERROR_INVALID_PARAM
};

// Performance test parameters
#define PERFORMANCE_TEST_CYCLES 1000
#define PERFORMANCE_TEST_CHANNELS 16
#define PERFORMANCE_TEST_FREQUENCY CLOCK_1MHZ

// Memory test patterns
#define MEMORY_TEST_PATTERNS_COUNT 4
static const uint32_t memory_test_patterns[MEMORY_TEST_PATTERNS_COUNT] = {
    0x00000000,  // All zeros
    0xFFFFFFFF,  // All ones
    0xAAAAAAAA,  // Alternating pattern
    0x55555555   // Inverted alternating pattern
};

// Function prototypes for test utilities
uint32_t get_pmt_test_vector(uint32_t index);
uint32_t get_start_test_vector(uint32_t index);
uint32_t get_clock_test_vector(uint32_t index);
const uint32_t* get_shift_reg_test_data(void);
const uint32_t* get_bcd_test_values(void);
const uint32_t* get_binary_test_values(void);
const uint32_t* get_correlation_test_pattern(uint32_t pattern_index);
const uint32_t* get_timing_test_sequence(uint32_t sequence_index);
uint32_t get_control_state_test_sequence(uint32_t index);
int get_error_test_case(uint32_t index);

// Test utility functions
uint32_t get_pmt_test_vector(uint32_t index) {
    if (index >= PMT_TEST_VECTORS_COUNT) {
        return 0;
    }
    return pmt_test_vectors[index];
}

uint32_t get_start_test_vector(uint32_t index) {
    if (index >= START_TEST_VECTORS_COUNT) {
        return 0;
    }
    return start_test_vectors[index];
}

uint32_t get_clock_test_vector(uint32_t index) {
    if (index >= CLOCK_TEST_VECTORS_COUNT) {
        return CLOCK_1MHZ;
    }
    return clock_test_vectors[index];
}

const uint32_t* get_shift_reg_test_data(void) {
    return shift_reg_test_data;
}

const uint32_t* get_bcd_test_values(void) {
    return bcd_test_values;
}

const uint32_t* get_binary_test_values(void) {
    return binary_test_values;
}

const uint32_t* get_correlation_test_pattern(uint32_t pattern_index) {
    if (pattern_index >= CORRELATION_TEST_PATTERNS_COUNT) {
        return correlation_test_patterns[0];
    }
    return correlation_test_patterns[pattern_index];
}

const uint32_t* get_timing_test_sequence(uint32_t sequence_index) {
    if (sequence_index >= TIMING_TEST_SEQUENCES_COUNT) {
        return timing_test_sequences[0];
    }
    return timing_test_sequences[sequence_index];
}

uint32_t get_control_state_test_sequence(uint32_t index) {
    if (index >= CONTROL_STATE_TEST_SEQUENCE_COUNT) {
        return CONTROL_STATE_IDLE;
    }
    return control_state_test_sequence[index];
}

int get_error_test_case(uint32_t index) {
    if (index >= ERROR_TEST_CASES_COUNT) {
        return CORRELATOR_SUCCESS;
    }
    return error_test_cases[index];
}

#endif // TEST_VECTORS_H
