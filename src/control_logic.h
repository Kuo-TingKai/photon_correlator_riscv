#ifndef CONTROL_LOGIC_H
#define CONTROL_LOGIC_H

#include "../include/riscv_headers.h"
#include "correlator_core.h"
#include "shift_register.h"
#include "counters.h"

// Control logic configuration
#define MAX_TIMING_SIGNALS 16
#define CLOCK_DIVIDER_MAX 1000

// Timing signal structure
typedef struct {
    uint32_t frequency;           // Signal frequency in Hz
    uint32_t period_us;           // Period in microseconds
    uint32_t duty_cycle;          // Duty cycle (0-100)
    uint32_t phase_offset;        // Phase offset in microseconds
    bool enabled;                 // Signal enabled flag
    uint32_t counter;             // Internal counter
    bool output;                  // Current output state
} timing_signal_t;

// Clock generator structure
typedef struct {
    timing_signal_t signals[MAX_TIMING_SIGNALS];
    uint32_t signal_count;
    uint32_t master_clock_freq;   // Master clock frequency
    uint32_t clock_divider;       // Clock divider value
    bool initialized;
} clock_generator_t;

// Control unit structure
typedef struct {
    // Input signals
    uint32_t start_signal;        // Start signal
    uint32_t stop_signal;         // Stop signal
    uint32_t reset_signal;        // Reset signal
    uint32_t enable_signal;       // Enable signal
    
    // Output signals
    uint32_t timing_clock;        // 1 µsec timing clock
    uint32_t delay_100usec;       // 100 µsec delay signal
    uint32_t read_clock;          // Read clock signal
    uint32_t read_in_gate;        // Read-in gate signal
    uint32_t clear_all;           // Clear all signal
    
    // Control state
    uint32_t state;               // Current state
    uint32_t counter;             // Internal counter
    uint32_t delay_counter;       // Delay counter
    
    // Clock generator
    clock_generator_t clock_gen;
    
    // Status
    bool initialized;
    bool running;
    uint32_t error_code;
} control_unit_t;

// State definitions
typedef enum {
    CONTROL_STATE_IDLE = 0,
    CONTROL_STATE_START,
    CONTROL_STATE_RUNNING,
    CONTROL_STATE_DELAY,
    CONTROL_STATE_READ,
    CONTROL_STATE_STOP,
    CONTROL_STATE_ERROR
} control_state_t;

// Control unit function prototypes
int control_unit_init(control_unit_t* control);
int control_unit_reset(control_unit_t* control);
int control_unit_set_start(control_unit_t* control, uint32_t start);
int control_unit_set_stop(control_unit_t* control, uint32_t stop);
int control_unit_set_reset(control_unit_t* control, uint32_t reset);
int control_unit_set_enable(control_unit_t* control, uint32_t enable);
int control_unit_update(control_unit_t* control);
int control_unit_get_state(control_unit_t* control);
int control_unit_get_timing_clock(control_unit_t* control, uint32_t* clock);
int control_unit_get_delay_100usec(control_unit_t* control, uint32_t* delay);
int control_unit_get_read_clock(control_unit_t* control, uint32_t* read_clk);
int control_unit_get_read_in_gate(control_unit_t* control, uint32_t* gate);
int control_unit_get_clear_all(control_unit_t* control, uint32_t* clear);
int control_unit_get_status(control_unit_t* control);

// Clock generator function prototypes
int clock_gen_init(clock_generator_t* gen, uint32_t master_freq);
int clock_gen_add_signal(clock_generator_t* gen, uint32_t freq, uint32_t duty_cycle, uint32_t phase_offset);
int clock_gen_remove_signal(clock_generator_t* gen, uint32_t signal_index);
int clock_gen_update(clock_generator_t* gen);
int clock_gen_get_signal(clock_generator_t* gen, uint32_t signal_index, bool* output);
int clock_gen_set_divider(clock_generator_t* gen, uint32_t divider);
int clock_gen_get_divider(clock_generator_t* gen, uint32_t* divider);
int clock_gen_get_status(clock_generator_t* gen);

// Timing control functions
int timing_generate_1usec_clock(control_unit_t* control);
int timing_generate_100usec_delay(control_unit_t* control);
int timing_generate_read_clock(control_unit_t* control);
int timing_generate_read_in_gate(control_unit_t* control);

// State machine functions
int state_machine_update(control_unit_t* control);
int state_machine_transition(control_unit_t* control, control_state_t new_state);
bool state_machine_can_transition(control_state_t from, control_state_t to);

// Utility functions
uint32_t calculate_period_us(uint32_t frequency_hz);
uint32_t calculate_duty_cycle_high_time(uint32_t period_us, uint32_t duty_cycle);
bool is_clock_edge(uint32_t current, uint32_t previous);
uint32_t get_clock_divider(uint32_t master_freq, uint32_t target_freq);

#endif // CONTROL_LOGIC_H
