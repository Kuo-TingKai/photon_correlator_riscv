#include "control_logic.h"

// Initialize control unit
int control_unit_init(control_unit_t* control) {
    if (control == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Initialize all fields
    memset(control, 0, sizeof(control_unit_t));
    
    // Initialize input signals
    control->start_signal = 0;
    control->stop_signal = 0;
    control->reset_signal = 0;
    control->enable_signal = 1; // Enable by default
    
    // Initialize output signals
    control->timing_clock = 0;
    control->delay_100usec = 0;
    control->read_clock = 0;
    control->read_in_gate = 0;
    control->clear_all = 0;
    
    // Initialize control state
    control->state = CONTROL_STATE_IDLE;
    control->counter = 0;
    control->delay_counter = 0;
    
    // Initialize clock generator
    clock_gen_init(&control->clock_gen, CLOCK_1MHZ);
    
    // Set status
    control->initialized = true;
    control->running = false;
    control->error_code = CORRELATOR_SUCCESS;
    
    return CORRELATOR_SUCCESS;
}

// Reset control unit
int control_unit_reset(control_unit_t* control) {
    if (control == NULL || !control->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Reset input signals
    control->start_signal = 0;
    control->stop_signal = 0;
    control->reset_signal = 0;
    control->enable_signal = 1;
    
    // Reset output signals
    control->timing_clock = 0;
    control->delay_100usec = 0;
    control->read_clock = 0;
    control->read_in_gate = 0;
    control->clear_all = 0;
    
    // Reset control state
    control->state = CONTROL_STATE_IDLE;
    control->counter = 0;
    control->delay_counter = 0;
    
    // Reset clock generator
    clock_gen_reset(&control->clock_gen);
    
    control->running = false;
    control->error_code = CORRELATOR_SUCCESS;
    
    return CORRELATOR_SUCCESS;
}

// Set start signal
int control_unit_set_start(control_unit_t* control, uint32_t start) {
    if (control == NULL || !control->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    control->start_signal = start;
    return CORRELATOR_SUCCESS;
}

// Set stop signal
int control_unit_set_stop(control_unit_t* control, uint32_t stop) {
    if (control == NULL || !control->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    control->stop_signal = stop;
    return CORRELATOR_SUCCESS;
}

// Set reset signal
int control_unit_set_reset(control_unit_t* control, uint32_t reset) {
    if (control == NULL || !control->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    control->reset_signal = reset;
    
    // If reset is active, reset the control unit
    if (reset) {
        return control_unit_reset(control);
    }
    
    return CORRELATOR_SUCCESS;
}

// Set enable signal
int control_unit_set_enable(control_unit_t* control, uint32_t enable) {
    if (control == NULL || !control->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    control->enable_signal = enable;
    return CORRELATOR_SUCCESS;
}

// Update control unit
int control_unit_update(control_unit_t* control) {
    if (control == NULL || !control->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Check if disabled
    if (!control->enable_signal) {
        return CORRELATOR_SUCCESS;
    }
    
    // Update clock generator
    clock_gen_update(&control->clock_gen);
    
    // Update state machine
    state_machine_update(control);
    
    // Generate timing signals
    timing_generate_1usec_clock(control);
    timing_generate_100usec_delay(control);
    timing_generate_read_clock(control);
    timing_generate_read_in_gate(control);
    
    return CORRELATOR_SUCCESS;
}

// Get control unit state
int control_unit_get_state(control_unit_t* control) {
    if (control == NULL || !control->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    return control->state;
}

// Get timing clock
int control_unit_get_timing_clock(control_unit_t* control, uint32_t* clock) {
    if (control == NULL || !control->initialized || clock == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    *clock = control->timing_clock;
    return CORRELATOR_SUCCESS;
}

// Get 100 µsec delay signal
int control_unit_get_delay_100usec(control_unit_t* control, uint32_t* delay) {
    if (control == NULL || !control->initialized || delay == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    *delay = control->delay_100usec;
    return CORRELATOR_SUCCESS;
}

// Get read clock
int control_unit_get_read_clock(control_unit_t* control, uint32_t* read_clk) {
    if (control == NULL || !control->initialized || read_clk == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    *read_clk = control->read_clock;
    return CORRELATOR_SUCCESS;
}

// Get read-in gate
int control_unit_get_read_in_gate(control_unit_t* control, uint32_t* gate) {
    if (control == NULL || !control->initialized || gate == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    *gate = control->read_in_gate;
    return CORRELATOR_SUCCESS;
}

// Get clear all signal
int control_unit_get_clear_all(control_unit_t* control, uint32_t* clear) {
    if (control == NULL || !control->initialized || clear == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    *clear = control->clear_all;
    return CORRELATOR_SUCCESS;
}

// Get control unit status
int control_unit_get_status(control_unit_t* control) {
    if (control == NULL || !control->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    return control->error_code;
}

// Initialize clock generator
int clock_gen_init(clock_generator_t* gen, uint32_t master_freq) {
    if (gen == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Initialize all fields
    memset(gen, 0, sizeof(clock_generator_t));
    
    gen->master_clock_freq = master_freq;
    gen->clock_divider = 1;
    gen->signal_count = 0;
    
    // Initialize all signals
    for (int i = 0; i < MAX_TIMING_SIGNALS; i++) {
        gen->signals[i].frequency = 0;
        gen->signals[i].period_us = 0;
        gen->signals[i].duty_cycle = 50; // 50% duty cycle by default
        gen->signals[i].phase_offset = 0;
        gen->signals[i].enabled = false;
        gen->signals[i].counter = 0;
        gen->signals[i].output = false;
    }
    
    gen->initialized = true;
    
    return CORRELATOR_SUCCESS;
}

// Add timing signal
int clock_gen_add_signal(clock_generator_t* gen, uint32_t freq, uint32_t duty_cycle, uint32_t phase_offset) {
    if (gen == NULL || !gen->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    if (gen->signal_count >= MAX_TIMING_SIGNALS) {
        return CORRELATOR_ERROR_OVERFLOW;
    }
    
    if (freq == 0 || duty_cycle > 100) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    uint32_t index = gen->signal_count;
    
    gen->signals[index].frequency = freq;
    gen->signals[index].period_us = calculate_period_us(freq);
    gen->signals[index].duty_cycle = duty_cycle;
    gen->signals[index].phase_offset = phase_offset;
    gen->signals[index].enabled = true;
    gen->signals[index].counter = 0;
    gen->signals[index].output = false;
    
    gen->signal_count++;
    
    return CORRELATOR_SUCCESS;
}

// Remove timing signal
int clock_gen_remove_signal(clock_generator_t* gen, uint32_t signal_index) {
    if (gen == NULL || !gen->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    if (signal_index >= gen->signal_count) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Shift remaining signals
    for (uint32_t i = signal_index; i < gen->signal_count - 1; i++) {
        gen->signals[i] = gen->signals[i + 1];
    }
    
    gen->signal_count--;
    
    return CORRELATOR_SUCCESS;
}

// Update clock generator
int clock_gen_update(clock_generator_t* gen) {
    if (gen == NULL || !gen->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Update all enabled signals
    for (uint32_t i = 0; i < gen->signal_count; i++) {
        if (gen->signals[i].enabled) {
            gen->signals[i].counter++;
            
            // Calculate high time based on duty cycle
            uint32_t high_time = calculate_duty_cycle_high_time(gen->signals[i].period_us, gen->signals[i].duty_cycle);
            
            // Update output based on counter and duty cycle
            if (gen->signals[i].counter < high_time) {
                gen->signals[i].output = true;
            } else if (gen->signals[i].counter < gen->signals[i].period_us) {
                gen->signals[i].output = false;
            } else {
                // Reset counter for next period
                gen->signals[i].counter = 0;
                gen->signals[i].output = true;
            }
        }
    }
    
    return CORRELATOR_SUCCESS;
}

// Get signal output
int clock_gen_get_signal(clock_generator_t* gen, uint32_t signal_index, bool* output) {
    if (gen == NULL || !gen->initialized || output == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    if (signal_index >= gen->signal_count) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    *output = gen->signals[signal_index].output;
    return CORRELATOR_SUCCESS;
}

// Set clock divider
int clock_gen_set_divider(clock_generator_t* gen, uint32_t divider) {
    if (gen == NULL || !gen->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    if (divider == 0 || divider > CLOCK_DIVIDER_MAX) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    gen->clock_divider = divider;
    return CORRELATOR_SUCCESS;
}

// Get clock divider
int clock_gen_get_divider(clock_generator_t* gen, uint32_t* divider) {
    if (gen == NULL || !gen->initialized || divider == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    *divider = gen->clock_divider;
    return CORRELATOR_SUCCESS;
}

// Get clock generator status
int clock_gen_get_status(clock_generator_t* gen) {
    if (gen == NULL || !gen->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    return gen->signal_count;
}

// Generate 1 µsec timing clock
int timing_generate_1usec_clock(control_unit_t* control) {
    if (control == NULL || !control->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Generate 1 µsec clock based on master clock
    // This is a simplified implementation
    control->counter++;
    
    // Generate 1 µsec pulse every 1 µsec (assuming 1 MHz master clock)
    if (control->counter >= 1) {
        control->timing_clock = 1;
        control->counter = 0;
    } else {
        control->timing_clock = 0;
    }
    
    return CORRELATOR_SUCCESS;
}

// Generate 100 µsec delay
int timing_generate_100usec_delay(control_unit_t* control) {
    if (control == NULL || !control->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Generate 100 µsec delay signal
    if (control->start_signal && !control->delay_100usec) {
        control->delay_counter = 100; // 100 µsec delay
        control->delay_100usec = 1;
    }
    
    if (control->delay_counter > 0) {
        control->delay_counter--;
        if (control->delay_counter == 0) {
            control->delay_100usec = 0;
        }
    }
    
    return CORRELATOR_SUCCESS;
}

// Generate read clock
int timing_generate_read_clock(control_unit_t* control) {
    if (control == NULL || !control->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Generate read clock based on timing clock
    // This is a simplified implementation
    static uint32_t read_counter = 0;
    
    if (control->timing_clock) {
        read_counter++;
        if (read_counter >= 100) { // 100 µsec period
            control->read_clock = 1;
            read_counter = 0;
        } else {
            control->read_clock = 0;
        }
    }
    
    return CORRELATOR_SUCCESS;
}

// Generate read-in gate
int timing_generate_read_in_gate(control_unit_t* control) {
    if (control == NULL || !control->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Generate read-in gate based on read clock
    control->read_in_gate = control->read_clock;
    
    return CORRELATOR_SUCCESS;
}

// Update state machine
int state_machine_update(control_unit_t* control) {
    if (control == NULL || !control->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    control_state_t current_state = (control_state_t)control->state;
    control_state_t next_state = current_state;
    
    // State machine logic
    switch (current_state) {
        case CONTROL_STATE_IDLE:
            if (control->start_signal && control->enable_signal) {
                next_state = CONTROL_STATE_START;
            }
            break;
            
        case CONTROL_STATE_START:
            if (control->delay_100usec) {
                next_state = CONTROL_STATE_RUNNING;
            }
            break;
            
        case CONTROL_STATE_RUNNING:
            if (control->stop_signal) {
                next_state = CONTROL_STATE_STOP;
            } else if (control->reset_signal) {
                next_state = CONTROL_STATE_IDLE;
            }
            break;
            
        case CONTROL_STATE_DELAY:
            if (control->delay_counter == 0) {
                next_state = CONTROL_STATE_READ;
            }
            break;
            
        case CONTROL_STATE_READ:
            next_state = CONTROL_STATE_RUNNING;
            break;
            
        case CONTROL_STATE_STOP:
            if (control->reset_signal) {
                next_state = CONTROL_STATE_IDLE;
            }
            break;
            
        case CONTROL_STATE_ERROR:
            if (control->reset_signal) {
                next_state = CONTROL_STATE_IDLE;
            }
            break;
            
        default:
            next_state = CONTROL_STATE_ERROR;
            break;
    }
    
    // Transition to new state
    if (next_state != current_state) {
        state_machine_transition(control, next_state);
    }
    
    return CORRELATOR_SUCCESS;
}

// Transition to new state
int state_machine_transition(control_unit_t* control, control_state_t new_state) {
    if (control == NULL || !control->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    control_state_t current_state = (control_state_t)control->state;
    
    // Check if transition is valid
    if (!state_machine_can_transition(current_state, new_state)) {
        control->error_code = CORRELATOR_ERROR_INVALID_PARAM;
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Perform state-specific actions
    switch (new_state) {
        case CONTROL_STATE_IDLE:
            control->running = false;
            control->clear_all = 1;
            break;
            
        case CONTROL_STATE_START:
            control->running = true;
            control->clear_all = 0;
            break;
            
        case CONTROL_STATE_RUNNING:
            control->running = true;
            control->clear_all = 0;
            break;
            
        case CONTROL_STATE_DELAY:
            control->delay_counter = 100; // 100 µsec delay
            break;
            
        case CONTROL_STATE_READ:
            control->read_clock = 1;
            control->read_in_gate = 1;
            break;
            
        case CONTROL_STATE_STOP:
            control->running = false;
            break;
            
        case CONTROL_STATE_ERROR:
            control->running = false;
            control->error_code = CORRELATOR_ERROR_INVALID_PARAM;
            break;
    }
    
    // Update state
    control->state = new_state;
    
    return CORRELATOR_SUCCESS;
}

// Check if state transition is valid
bool state_machine_can_transition(control_state_t from, control_state_t to) {
    // Define valid transitions
    switch (from) {
        case CONTROL_STATE_IDLE:
            return (to == CONTROL_STATE_START || to == CONTROL_STATE_ERROR);
            
        case CONTROL_STATE_START:
            return (to == CONTROL_STATE_RUNNING || to == CONTROL_STATE_ERROR);
            
        case CONTROL_STATE_RUNNING:
            return (to == CONTROL_STATE_DELAY || to == CONTROL_STATE_STOP || to == CONTROL_STATE_ERROR);
            
        case CONTROL_STATE_DELAY:
            return (to == CONTROL_STATE_READ || to == CONTROL_STATE_ERROR);
            
        case CONTROL_STATE_READ:
            return (to == CONTROL_STATE_RUNNING || to == CONTROL_STATE_ERROR);
            
        case CONTROL_STATE_STOP:
            return (to == CONTROL_STATE_IDLE || to == CONTROL_STATE_ERROR);
            
        case CONTROL_STATE_ERROR:
            return (to == CONTROL_STATE_IDLE);
            
        default:
            return false;
    }
}

// Calculate period in microseconds
uint32_t calculate_period_us(uint32_t frequency_hz) {
    if (frequency_hz == 0) {
        return 0;
    }
    
    return 1000000 / frequency_hz; // Convert Hz to µs
}

// Calculate duty cycle high time
uint32_t calculate_duty_cycle_high_time(uint32_t period_us, uint32_t duty_cycle) {
    if (duty_cycle > 100) {
        duty_cycle = 100;
    }
    
    return (period_us * duty_cycle) / 100;
}

// Check if clock edge occurred
bool is_clock_edge(uint32_t current, uint32_t previous) {
    return (current == 1) && (previous == 0);
}

// Get clock divider for target frequency
uint32_t get_clock_divider(uint32_t master_freq, uint32_t target_freq) {
    if (target_freq == 0 || master_freq < target_freq) {
        return 1;
    }
    
    return master_freq / target_freq;
}
