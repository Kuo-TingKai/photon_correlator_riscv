#include "correlator_core.h"

// Initialize correlator core
int correlator_init(correlator_core_t* correlator) {
    if (correlator == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Initialize all fields to zero
    memset(correlator, 0, sizeof(correlator_core_t));
    
    // Set default clock frequency to 1 MHz
    correlator->clock_freq = CLOCK_1MHZ;
    
    // Initialize shift register
    for (int i = 0; i < SHIFT_REGISTER_LENGTH; i++) {
        correlator->shift_register[i] = 0;
    }
    correlator->shift_reg_index = 0;
    
    // Initialize BCD counters
    for (int i = 0; i < BCD_COUNTER_WIDTH; i++) {
        correlator->bcd_counter1[i] = 0;
        correlator->bcd_counter2[i] = 0;
        correlator->bcd_counter3[i] = 0;
        correlator->bcd_counter4[i] = 0;
        correlator->bcd_counter5[i] = 0;
        correlator->bcd_counter6[i] = 0;
    }
    
    // Initialize binary counters
    for (int i = 0; i < MAX_CHANNELS; i++) {
        correlator->binary_counters[i] = 0;
        correlator->correlation_data[i] = 0;
    }
    
    // Initialize control signals
    correlator->clear_signal = 0;
    correlator->read_clock = 0;
    correlator->aperture_window = 0;
    correlator->timing_clock = 0;
    correlator->delay_100usec = 0;
    correlator->read_in_gate = 0;
    
    // Initialize address registers
    correlator->address_registers[0] = 0; // Address register A
    correlator->address_registers[1] = 0; // Address register B
    
    // Set status
    correlator->initialized = true;
    correlator->running = false;
    correlator->error_code = CORRELATOR_SUCCESS;
    
    return CORRELATOR_SUCCESS;
}

// Reset correlator core
int correlator_reset(correlator_core_t* correlator) {
    if (correlator == NULL || !correlator->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Clear all counters and registers
    correlator->shift_reg_index = 0;
    for (int i = 0; i < SHIFT_REGISTER_LENGTH; i++) {
        correlator->shift_register[i] = 0;
    }
    
    // Reset BCD counters
    for (int i = 0; i < BCD_COUNTER_WIDTH; i++) {
        correlator->bcd_counter1[i] = 0;
        correlator->bcd_counter2[i] = 0;
        correlator->bcd_counter3[i] = 0;
        correlator->bcd_counter4[i] = 0;
        correlator->bcd_counter5[i] = 0;
        correlator->bcd_counter6[i] = 0;
    }
    
    // Reset binary counters
    for (int i = 0; i < MAX_CHANNELS; i++) {
        correlator->binary_counters[i] = 0;
        correlator->correlation_data[i] = 0;
    }
    
    // Reset control signals
    correlator->clear_signal = 0;
    correlator->read_clock = 0;
    correlator->address_registers[0] = 0;
    correlator->address_registers[1] = 0;
    
    correlator->running = false;
    correlator->error_code = CORRELATOR_SUCCESS;
    
    return CORRELATOR_SUCCESS;
}

// Set clock frequency
int correlator_set_clock_freq(correlator_core_t* correlator, uint32_t freq) {
    if (correlator == NULL || !correlator->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Validate frequency
    if (freq != CLOCK_1KHZ && freq != CLOCK_10KHZ && 
        freq != CLOCK_100KHZ && freq != CLOCK_1MHZ) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    correlator->clock_freq = freq;
    return CORRELATOR_SUCCESS;
}

// Process input signals (PMT and Start)
int correlator_process_input(correlator_core_t* correlator, uint32_t pmt_input, uint32_t start_input) {
    if (correlator == NULL || !correlator->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Store input signals
    correlator->pmt_input = pmt_input;
    correlator->start_signal = start_input;
    
    // Generate timing clock (1 µsec pulse)
    correlator->timing_clock = 1;
    
    // Process start signal with AND gate logic (as per Fig. 7.5)
    if (start_input && !correlator->delay_100usec) {
        // Generate 100 µsec delay signal
        correlator->delay_100usec = 1;
        correlator->running = true;
    }
    
    // Update shift register if PMT input is active
    if (pmt_input) {
        correlator_update_shift_register(correlator);
    }
    
    // Update counters
    correlator_update_counters(correlator);
    
    // Calculate correlation
    correlator_calculate_correlation(correlator);
    
    return CORRELATOR_SUCCESS;
}

// Update shift register (delay line)
int correlator_update_shift_register(correlator_core_t* correlator) {
    if (correlator == NULL || !correlator->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Shift register operation with clock
    if (correlator->delay_100usec) {
        // Shift data through the register
        for (int i = SHIFT_REGISTER_LENGTH - 1; i > 0; i--) {
            correlator->shift_register[i] = correlator->shift_register[i - 1];
        }
        correlator->shift_register[0] = correlator->pmt_input;
        
        // Update index
        correlator->shift_reg_index = (correlator->shift_reg_index + 1) % SHIFT_REGISTER_LENGTH;
    }
    
    return CORRELATOR_SUCCESS;
}

// Update BCD and binary counters
int correlator_update_counters(correlator_core_t* correlator) {
    if (correlator == NULL || !correlator->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Clear counters if clear signal is active
    if (correlator->clear_signal) {
        for (int i = 0; i < BCD_COUNTER_WIDTH; i++) {
            correlator->bcd_counter1[i] = 0;
            correlator->bcd_counter2[i] = 0;
            correlator->bcd_counter3[i] = 0;
            correlator->bcd_counter4[i] = 0;
            correlator->bcd_counter5[i] = 0;
            correlator->bcd_counter6[i] = 0;
        }
        for (int i = 0; i < MAX_CHANNELS; i++) {
            correlator->binary_counters[i] = 0;
        }
        return CORRELATOR_SUCCESS;
    }
    
    // Update BCD counters based on shift register outputs
    // Counter 1: connected to shift register outputs 0-3
    if (correlator->shift_register[0]) {
        // Increment BCD counter 1
        correlator->bcd_counter1[0]++;
        if (correlator->bcd_counter1[0] > 9) {
            correlator->bcd_counter1[0] = 0;
            correlator->bcd_counter1[1]++;
            if (correlator->bcd_counter1[1] > 9) {
                correlator->bcd_counter1[1] = 0;
                correlator->bcd_counter1[2]++;
                if (correlator->bcd_counter1[2] > 9) {
                    correlator->bcd_counter1[2] = 0;
                    correlator->bcd_counter1[3]++;
                    if (correlator->bcd_counter1[3] > 9) {
                        correlator->bcd_counter1[3] = 0; // Overflow
                    }
                }
            }
        }
    }
    
    // Counter 2: connected to shift register outputs 4-7
    if (correlator->shift_register[4]) {
        // Increment BCD counter 2
        correlator->bcd_counter2[0]++;
        if (correlator->bcd_counter2[0] > 9) {
            correlator->bcd_counter2[0] = 0;
            correlator->bcd_counter2[1]++;
            if (correlator->bcd_counter2[1] > 9) {
                correlator->bcd_counter2[1] = 0;
                correlator->bcd_counter2[2]++;
                if (correlator->bcd_counter2[2] > 9) {
                    correlator->bcd_counter2[2] = 0;
                    correlator->bcd_counter2[3]++;
                    if (correlator->bcd_counter2[3] > 9) {
                        correlator->bcd_counter2[3] = 0; // Overflow
                    }
                }
            }
        }
    }
    
    // Update binary counters for correlation channels
    for (int i = 0; i < MAX_CHANNELS; i++) {
        if (i < SHIFT_REGISTER_LENGTH && correlator->shift_register[i]) {
            correlator->binary_counters[i]++;
        }
    }
    
    return CORRELATOR_SUCCESS;
}

// Calculate correlation function
int correlator_calculate_correlation(correlator_core_t* correlator) {
    if (correlator == NULL || !correlator->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Simple correlation calculation based on shift register outputs
    // This implements the AND gate logic from the circuit diagrams
    for (int i = 0; i < MAX_CHANNELS; i++) {
        if (i < SHIFT_REGISTER_LENGTH) {
            // Correlation = current input AND delayed input
            correlator->correlation_data[i] = correlator->pmt_input & correlator->shift_register[i];
        }
    }
    
    return CORRELATOR_SUCCESS;
}

// Read correlation data
int correlator_read_data(correlator_core_t* correlator, uint32_t* data, uint32_t channel) {
    if (correlator == NULL || !correlator->initialized || data == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    if (channel >= MAX_CHANNELS) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    *data = correlator->correlation_data[channel];
    return CORRELATOR_SUCCESS;
}

// Get correlator status
int correlator_get_status(correlator_core_t* correlator) {
    if (correlator == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    return correlator->error_code;
}

// Select clock frequency
int correlator_select_clock(correlator_core_t* correlator, uint32_t clock_select) {
    if (correlator == NULL || !correlator->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    uint32_t freq;
    switch (clock_select) {
        case 0: freq = CLOCK_1KHZ; break;
        case 1: freq = CLOCK_10KHZ; break;
        case 2: freq = CLOCK_100KHZ; break;
        case 3: freq = CLOCK_1MHZ; break;
        default: return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    return correlator_set_clock_freq(correlator, freq);
}

// Get clock period in microseconds
uint32_t correlator_get_clock_period(correlator_core_t* correlator) {
    if (correlator == NULL || !correlator->initialized) {
        return 0;
    }
    
    return 1000000 / correlator->clock_freq; // Convert Hz to µs
}

// Set clear signal
int correlator_set_clear(correlator_core_t* correlator, bool clear) {
    if (correlator == NULL || !correlator->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    correlator->clear_signal = clear ? 1 : 0;
    return CORRELATOR_SUCCESS;
}

// Set aperture window
int correlator_set_aperture_window(correlator_core_t* correlator, uint32_t window) {
    if (correlator == NULL || !correlator->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    correlator->aperture_window = window;
    return CORRELATOR_SUCCESS;
}

// Generate read clock
int correlator_generate_read_clock(correlator_core_t* correlator) {
    if (correlator == NULL || !correlator->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Generate read clock signal (as per Fig. 7.5)
    correlator->read_clock = 1;
    
    // Generate read-in gate signal
    correlator->read_in_gate = 1;
    
    return CORRELATOR_SUCCESS;
}

// Write to RAM (for 8085 interface)
int correlator_write_to_ram(correlator_core_t* correlator, uint32_t address, uint32_t data) {
    if (correlator == NULL || !correlator->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Simulate RAM write operation
    // In a real implementation, this would interface with actual RAM
    if (address < CORRELATION_WINDOW_SIZE) {
        // Store data in correlation_data array
        correlator->correlation_data[address % MAX_CHANNELS] = data;
        return CORRELATOR_SUCCESS;
    }
    
    return CORRELATOR_ERROR_INVALID_PARAM;
}

// Read from RAM (for 8085 interface)
int correlator_read_from_ram(correlator_core_t* correlator, uint32_t address, uint32_t* data) {
    if (correlator == NULL || !correlator->initialized || data == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Simulate RAM read operation
    if (address < CORRELATION_WINDOW_SIZE) {
        *data = correlator->correlation_data[address % MAX_CHANNELS];
        return CORRELATOR_SUCCESS;
    }
    
    return CORRELATOR_ERROR_INVALID_PARAM;
}

// Interface to 8085 microprocessor
int correlator_interface_to_8085(correlator_core_t* correlator, uint32_t* port_b_data) {
    if (correlator == NULL || !correlator->initialized || port_b_data == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Generate Port B data for 8085 interface
    // This implements the multiplexer logic from Fig. 7.6
    *port_b_data = 0;
    
    // Combine data from all channels
    for (int i = 0; i < MAX_CHANNELS; i++) {
        if (correlator->correlation_data[i]) {
            SET_BIT(*port_b_data, i);
        }
    }
    
    // Update address registers
    correlator->address_registers[0] = (correlator->address_registers[0] + 1) % CORRELATION_WINDOW_SIZE;
    correlator->address_registers[1] = correlator->address_registers[0];
    
    return CORRELATOR_SUCCESS;
}
