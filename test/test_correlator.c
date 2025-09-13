#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../src/correlator_core.h"
#include "../src/shift_register.h"
#include "../src/counters.h"
#include "../src/control_logic.h"

// Test result tracking
static int tests_run = 0;
static int tests_passed = 0;
static int tests_failed = 0;

// Test macros
#define TEST_ASSERT(condition, message) \
    do { \
        tests_run++; \
        if (condition) { \
            tests_passed++; \
            printf("PASS: %s\n", message); \
        } else { \
            tests_failed++; \
            printf("FAIL: %s\n", message); \
        } \
    } while (0)

#define TEST_EQUAL(actual, expected, message) \
    TEST_ASSERT((actual) == (expected), message)

#define TEST_NOT_NULL(ptr, message) \
    TEST_ASSERT((ptr) != NULL, message)

// Test functions
void test_correlator_core(void);
void test_shift_register(void);
void test_counters(void);
void test_control_logic(void);
void test_integration(void);

// Test correlator core
void test_correlator_core(void) {
    printf("\n=== Testing Correlator Core ===\n");
    
    correlator_core_t correlator;
    
    // Test initialization
    TEST_EQUAL(correlator_init(&correlator), CORRELATOR_SUCCESS, "Correlator initialization");
    TEST_EQUAL(correlator.initialized, true, "Correlator initialized flag");
    TEST_EQUAL(correlator.running, false, "Correlator running flag");
    TEST_EQUAL(correlator.clock_freq, CLOCK_1MHZ, "Default clock frequency");
    
    // Test reset
    TEST_EQUAL(correlator_reset(&correlator), CORRELATOR_SUCCESS, "Correlator reset");
    TEST_EQUAL(correlator.running, false, "Correlator running after reset");
    
    // Test clock frequency setting
    TEST_EQUAL(correlator_set_clock_freq(&correlator, CLOCK_100KHZ), CORRELATOR_SUCCESS, "Set clock frequency");
    TEST_EQUAL(correlator.clock_freq, CLOCK_100KHZ, "Clock frequency set correctly");
    
    // Test invalid clock frequency
    TEST_EQUAL(correlator_set_clock_freq(&correlator, 50000), CORRELATOR_ERROR_INVALID_PARAM, "Invalid clock frequency rejected");
    
    // Test input processing
    TEST_EQUAL(correlator_process_input(&correlator, 1, 1), CORRELATOR_SUCCESS, "Process PMT input");
    TEST_EQUAL(correlator.pmt_input, 1, "PMT input stored");
    TEST_EQUAL(correlator.start_signal, 1, "Start signal stored");
    
    // Test data reading
    uint32_t data;
    TEST_EQUAL(correlator_read_data(&correlator, &data, 0), CORRELATOR_SUCCESS, "Read correlation data");
    
    // Test invalid parameters
    TEST_EQUAL(correlator_init(NULL), CORRELATOR_ERROR_INVALID_PARAM, "NULL correlator initialization");
    TEST_EQUAL(correlator_read_data(&correlator, NULL, 0), CORRELATOR_ERROR_INVALID_PARAM, "NULL data pointer");
    TEST_EQUAL(correlator_read_data(&correlator, &data, MAX_CHANNELS), CORRELATOR_ERROR_INVALID_PARAM, "Invalid channel number");
}

// Test shift register
void test_shift_register(void) {
    printf("\n=== Testing Shift Register ===\n");
    
    shift_register_t reg;
    
    // Test initialization
    TEST_EQUAL(shift_reg_init(&reg, 64), CORRELATOR_SUCCESS, "Shift register initialization");
    TEST_EQUAL(reg.initialized, true, "Shift register initialized flag");
    TEST_EQUAL(reg.length, 64, "Shift register length");
    
    // Test invalid initialization
    TEST_EQUAL(shift_reg_init(&reg, 0), CORRELATOR_ERROR_INVALID_PARAM, "Zero length rejected");
    TEST_EQUAL(shift_reg_init(&reg, MAX_SHIFT_REG_LENGTH + 1), CORRELATOR_ERROR_INVALID_PARAM, "Excessive length rejected");
    
    // Test reset
    TEST_EQUAL(shift_reg_reset(&reg), CORRELATOR_SUCCESS, "Shift register reset");
    TEST_EQUAL(reg.position, 0, "Position reset to 0");
    
    // Test shifting
    TEST_EQUAL(shift_reg_set_clock(&reg, 1), CORRELATOR_SUCCESS, "Set clock input");
    TEST_EQUAL(shift_reg_set_data(&reg, 1), CORRELATOR_SUCCESS, "Set data input");
    TEST_EQUAL(shift_reg_shift(&reg, 1), CORRELATOR_SUCCESS, "Shift data");
    
    // Test output
    uint32_t output;
    TEST_EQUAL(shift_reg_get_output(&reg, 0, &output), CORRELATOR_SUCCESS, "Get output");
    TEST_EQUAL(output, 1, "Output value correct");
    
    // Test parallel load
    uint32_t test_data[] = {1, 0, 1, 0, 1, 1, 0, 0};
    TEST_EQUAL(shift_reg_parallel_load(&reg, test_data, 8), CORRELATOR_SUCCESS, "Parallel load");
    
    // Test status
    int status = shift_reg_get_status(&reg);
    TEST_ASSERT(status >= 0, "Get status");
    
    // Test invalid parameters
    TEST_EQUAL(shift_reg_init(NULL, 64), CORRELATOR_ERROR_INVALID_PARAM, "NULL register initialization");
    TEST_EQUAL(shift_reg_get_output(&reg, 64, &output), CORRELATOR_ERROR_INVALID_PARAM, "Invalid position");
}

// Test counters
void test_counters(void) {
    printf("\n=== Testing Counters ===\n");
    
    // Test BCD counter
    bcd_counter_t bcd_counter;
    TEST_EQUAL(bcd_counter_init(&bcd_counter), CORRELATOR_SUCCESS, "BCD counter initialization");
    TEST_EQUAL(bcd_counter.initialized, true, "BCD counter initialized flag");
    
    // Test BCD counter increment
    TEST_EQUAL(bcd_counter_set_clock(&bcd_counter, 1), CORRELATOR_SUCCESS, "Set BCD clock");
    TEST_EQUAL(bcd_counter_increment(&bcd_counter), CORRELATOR_SUCCESS, "BCD counter increment");
    
    // Test BCD counter value
    uint32_t bcd_value;
    TEST_EQUAL(bcd_counter_get_value(&bcd_counter, &bcd_value), CORRELATOR_SUCCESS, "Get BCD value");
    TEST_EQUAL(bcd_value, 1, "BCD value correct");
    
    // Test binary counter
    binary_counter_t bin_counter;
    TEST_EQUAL(binary_counter_init(&bin_counter, 1000), CORRELATOR_SUCCESS, "Binary counter initialization");
    TEST_EQUAL(bin_counter.initialized, true, "Binary counter initialized flag");
    TEST_EQUAL(bin_counter.max_value, 1000, "Binary counter max value");
    
    // Test binary counter increment
    TEST_EQUAL(binary_counter_set_clock(&bin_counter, 1), CORRELATOR_SUCCESS, "Set binary clock");
    TEST_EQUAL(binary_counter_increment(&bin_counter), CORRELATOR_SUCCESS, "Binary counter increment");
    
    // Test binary counter value
    uint32_t bin_value;
    TEST_EQUAL(binary_counter_get_value(&bin_counter, &bin_value), CORRELATOR_SUCCESS, "Get binary value");
    TEST_EQUAL(bin_value, 1, "Binary value correct");
    
    // Test counter array
    counter_array_t counter_array;
    TEST_EQUAL(counter_array_init(&counter_array, 8), CORRELATOR_SUCCESS, "Counter array initialization");
    TEST_EQUAL(counter_array.initialized, true, "Counter array initialized flag");
    TEST_EQUAL(counter_array.channel_count, 8, "Counter array channel count");
    
    // Test counter array increment
    TEST_EQUAL(counter_array_increment(&counter_array, 0), CORRELATOR_SUCCESS, "Counter array increment");
    
    // Test counter array value
    uint32_t array_value;
    TEST_EQUAL(counter_array_get_value(&counter_array, 0, &array_value), CORRELATOR_SUCCESS, "Get counter array value");
    TEST_EQUAL(array_value, 1, "Counter array value correct");
    
    // Test utility functions
    uint32_t bcd_digits[] = {1, 2, 3, 4};
    uint32_t binary = bcd_to_binary(bcd_digits, 4);
    TEST_EQUAL(binary, 4321, "BCD to binary conversion");
    
    uint32_t bcd_result[4];
    TEST_EQUAL(binary_to_bcd(4321, bcd_result, 4), CORRELATOR_SUCCESS, "Binary to BCD conversion");
    TEST_EQUAL(bcd_result[0], 1, "BCD digit 0 correct");
    TEST_EQUAL(bcd_result[1], 2, "BCD digit 1 correct");
    TEST_EQUAL(bcd_result[2], 3, "BCD digit 2 correct");
    TEST_EQUAL(bcd_result[3], 4, "BCD digit 3 correct");
}

// Test control logic
void test_control_logic(void) {
    printf("\n=== Testing Control Logic ===\n");
    
    control_unit_t control;
    
    // Test initialization
    TEST_EQUAL(control_unit_init(&control), CORRELATOR_SUCCESS, "Control unit initialization");
    TEST_EQUAL(control.initialized, true, "Control unit initialized flag");
    TEST_EQUAL(control.state, CONTROL_STATE_IDLE, "Initial state");
    
    // Test signal setting
    TEST_EQUAL(control_unit_set_start(&control, 1), CORRELATOR_SUCCESS, "Set start signal");
    TEST_EQUAL(control.start_signal, 1, "Start signal set");
    
    TEST_EQUAL(control_unit_set_stop(&control, 1), CORRELATOR_SUCCESS, "Set stop signal");
    TEST_EQUAL(control.stop_signal, 1, "Stop signal set");
    
    TEST_EQUAL(control_unit_set_reset(&control, 1), CORRELATOR_SUCCESS, "Set reset signal");
    TEST_EQUAL(control.reset_signal, 1, "Reset signal set");
    
    // Test update
    TEST_EQUAL(control_unit_update(&control), CORRELATOR_SUCCESS, "Control unit update");
    
    // Test state
    int state = control_unit_get_state(&control);
    TEST_ASSERT(state >= 0, "Get control state");
    
    // Test timing signals
    uint32_t timing_clock, delay_100usec, read_clock, read_in_gate, clear_all;
    TEST_EQUAL(control_unit_get_timing_clock(&control, &timing_clock), CORRELATOR_SUCCESS, "Get timing clock");
    TEST_EQUAL(control_unit_get_delay_100usec(&control, &delay_100usec), CORRELATOR_SUCCESS, "Get delay 100µs");
    TEST_EQUAL(control_unit_get_read_clock(&control, &read_clock), CORRELATOR_SUCCESS, "Get read clock");
    TEST_EQUAL(control_unit_get_read_in_gate(&control, &read_in_gate), CORRELATOR_SUCCESS, "Get read-in gate");
    TEST_EQUAL(control_unit_get_clear_all(&control, &clear_all), CORRELATOR_SUCCESS, "Get clear all");
    
    // Test clock generator
    clock_generator_t clock_gen;
    TEST_EQUAL(clock_gen_init(&clock_gen, CLOCK_1MHZ), CORRELATOR_SUCCESS, "Clock generator initialization");
    TEST_EQUAL(clock_gen.initialized, true, "Clock generator initialized flag");
    
    // Test adding timing signal
    TEST_EQUAL(clock_gen_add_signal(&clock_gen, 1000, 50, 0), CORRELATOR_SUCCESS, "Add timing signal");
    TEST_EQUAL(clock_gen.signal_count, 1, "Signal count correct");
    
    // Test clock generator update
    TEST_EQUAL(clock_gen_update(&clock_gen), CORRELATOR_SUCCESS, "Clock generator update");
    
    // Test invalid parameters
    TEST_EQUAL(control_unit_init(NULL), CORRELATOR_ERROR_INVALID_PARAM, "NULL control unit initialization");
    TEST_EQUAL(clock_gen_init(NULL, CLOCK_1MHZ), CORRELATOR_ERROR_INVALID_PARAM, "NULL clock generator initialization");
}

// Test integration
void test_integration(void) {
    printf("\n=== Testing Integration ===\n");
    
    correlator_core_t correlator;
    control_unit_t control;
    
    // Initialize both systems
    TEST_EQUAL(correlator_init(&correlator), CORRELATOR_SUCCESS, "Correlator initialization");
    TEST_EQUAL(control_unit_init(&control), CORRELATOR_SUCCESS, "Control unit initialization");
    
    // Set up control signals
    TEST_EQUAL(control_unit_set_start(&control, 1), CORRELATOR_SUCCESS, "Set start signal");
    TEST_EQUAL(control_unit_set_enable(&control, 1), CORRELATOR_SUCCESS, "Set enable signal");
    
    // Update control unit
    TEST_EQUAL(control_unit_update(&control), CORRELATOR_SUCCESS, "Control unit update");
    
    // Process input with correlator
    TEST_EQUAL(correlator_process_input(&correlator, 1, 1), CORRELATOR_SUCCESS, "Process input");
    
    // Check that correlator is running
    TEST_EQUAL(correlator.running, true, "Correlator running after input");
    
    // Update control unit again
    TEST_EQUAL(control_unit_update(&control), CORRELATOR_SUCCESS, "Control unit update 2");
    
    // Check timing signals
    uint32_t timing_clock, delay_100usec;
    TEST_EQUAL(control_unit_get_timing_clock(&control, &timing_clock), CORRELATOR_SUCCESS, "Get timing clock");
    TEST_EQUAL(control_unit_get_delay_100usec(&control, &delay_100usec), CORRELATOR_SUCCESS, "Get delay 100µs");
    
    // Test data reading
    uint32_t data;
    TEST_EQUAL(correlator_read_data(&correlator, &data, 0), CORRELATOR_SUCCESS, "Read correlation data");
    
    // Test reset
    TEST_EQUAL(correlator_reset(&correlator), CORRELATOR_SUCCESS, "Correlator reset");
    TEST_EQUAL(control_unit_reset(&control), CORRELATOR_SUCCESS, "Control unit reset");
    
    // Check reset state
    TEST_EQUAL(correlator.running, false, "Correlator not running after reset");
    TEST_EQUAL(control.state, CONTROL_STATE_IDLE, "Control unit in idle state after reset");
}

// Main test function
int main(void) {
    printf("RISC-V Photon Correlator Test Suite\n");
    printf("====================================\n");
    
    // Run all tests
    test_correlator_core();
    test_shift_register();
    test_counters();
    test_control_logic();
    test_integration();
    
    // Print results
    printf("\n=== Test Results ===\n");
    printf("Tests run: %d\n", tests_run);
    printf("Tests passed: %d\n", tests_passed);
    printf("Tests failed: %d\n", tests_failed);
    
    if (tests_failed == 0) {
        printf("\nAll tests passed! ✓\n");
        return 0;
    } else {
        printf("\nSome tests failed! ✗\n");
        return 1;
    }
}
