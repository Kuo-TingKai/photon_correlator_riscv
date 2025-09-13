#ifndef CORRELATOR_CORE_H
#define CORRELATOR_CORE_H

#include "../include/riscv_headers.h"

// Photon correlator core structure
typedef struct {
    // Input signals
    uint32_t pmt_input;           // PMT input signal
    uint32_t start_signal;        // Start signal
    uint32_t clock_freq;          // Selected clock frequency
    
    // Shift register for delay line
    uint32_t shift_register[SHIFT_REGISTER_LENGTH];
    uint32_t shift_reg_index;     // Current position in shift register
    
    // BCD counters (as per Fig. 7.5)
    uint32_t bcd_counter1[BCD_COUNTER_WIDTH];
    uint32_t bcd_counter2[BCD_COUNTER_WIDTH];
    uint32_t bcd_counter3[BCD_COUNTER_WIDTH];
    uint32_t bcd_counter4[BCD_COUNTER_WIDTH];
    uint32_t bcd_counter5[BCD_COUNTER_WIDTH];
    uint32_t bcd_counter6[BCD_COUNTER_WIDTH];
    
    // Binary counters for correlation channels
    uint32_t binary_counters[MAX_CHANNELS];
    
    // Control signals
    uint32_t clear_signal;        // Clear all counters
    uint32_t read_clock;          // Read clock signal
    uint32_t aperture_window;     // Aperture window select
    
    // Output data
    uint32_t correlation_data[MAX_CHANNELS];
    uint32_t address_registers[2]; // Address registers A and B
    
    // Timing control
    uint32_t timing_clock;        // 1 µsec timing clock
    uint32_t delay_100usec;       // 100 µsec delay signal
    uint32_t read_in_gate;        // Read-in gate signal
    
    // Status flags
    bool initialized;
    bool running;
    uint32_t error_code;
} correlator_core_t;

// Function prototypes for correlator core
int correlator_init(correlator_core_t* correlator);
int correlator_reset(correlator_core_t* correlator);
int correlator_set_clock_freq(correlator_core_t* correlator, uint32_t freq);
int correlator_process_input(correlator_core_t* correlator, uint32_t pmt_input, uint32_t start_input);
int correlator_update_shift_register(correlator_core_t* correlator);
int correlator_update_counters(correlator_core_t* correlator);
int correlator_calculate_correlation(correlator_core_t* correlator);
int correlator_read_data(correlator_core_t* correlator, uint32_t* data, uint32_t channel);
int correlator_get_status(correlator_core_t* correlator);

// Clock selection functions
int correlator_select_clock(correlator_core_t* correlator, uint32_t clock_select);
uint32_t correlator_get_clock_period(correlator_core_t* correlator);

// Control signal functions
int correlator_set_clear(correlator_core_t* correlator, bool clear);
int correlator_set_aperture_window(correlator_core_t* correlator, uint32_t window);
int correlator_generate_read_clock(correlator_core_t* correlator);

// Memory interface functions (for 8085 microprocessor interface)
int correlator_write_to_ram(correlator_core_t* correlator, uint32_t address, uint32_t data);
int correlator_read_from_ram(correlator_core_t* correlator, uint32_t address, uint32_t* data);
int correlator_interface_to_8085(correlator_core_t* correlator, uint32_t* port_b_data);

#endif // CORRELATOR_CORE_H
