#include "shift_register.h"

// Initialize shift register
int shift_reg_init(shift_register_t* reg, uint32_t length) {
    if (reg == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Validate length
    if (length == 0 || length > MAX_SHIFT_REG_LENGTH) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Initialize all fields
    memset(reg, 0, sizeof(shift_register_t));
    
    // Set length
    reg->length = length;
    reg->position = 0;
    
    // Initialize data array
    for (uint32_t i = 0; i < MAX_SHIFT_REG_LENGTH; i++) {
        reg->data[i] = 0;
    }
    
    // Set default control signals
    reg->clock_input = 0;
    reg->data_input = 0;
    reg->clear_input = 0;
    reg->enable_input = 1;  // Enable by default
    
    reg->initialized = true;
    
    return CORRELATOR_SUCCESS;
}

// Reset shift register
int shift_reg_reset(shift_register_t* reg) {
    if (reg == NULL || !reg->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Clear all data
    for (uint32_t i = 0; i < reg->length; i++) {
        reg->data[i] = 0;
    }
    
    // Reset position
    reg->position = 0;
    
    // Reset control signals
    reg->clock_input = 0;
    reg->data_input = 0;
    reg->clear_input = 0;
    reg->enable_input = 1;
    
    return CORRELATOR_SUCCESS;
}

// Shift data through register
int shift_reg_shift(shift_register_t* reg, uint32_t data_in) {
    if (reg == NULL || !reg->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Check if clear signal is active
    if (reg->clear_input) {
        return shift_reg_reset(reg);
    }
    
    // Check if enable signal is active
    if (!reg->enable_input) {
        return CORRELATOR_SUCCESS; // No operation when disabled
    }
    
    // Check if clock signal is active (rising edge)
    if (reg->clock_input) {
        // Shift data from right to left
        for (uint32_t i = reg->length - 1; i > 0; i--) {
            reg->data[i] = reg->data[i - 1];
        }
        
        // Insert new data at position 0
        reg->data[0] = data_in;
        
        // Update position
        reg->position = (reg->position + 1) % reg->length;
    }
    
    return CORRELATOR_SUCCESS;
}

// Set clock input
int shift_reg_set_clock(shift_register_t* reg, uint32_t clock) {
    if (reg == NULL || !reg->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    reg->clock_input = clock;
    return CORRELATOR_SUCCESS;
}

// Set data input
int shift_reg_set_data(shift_register_t* reg, uint32_t data) {
    if (reg == NULL || !reg->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    reg->data_input = data;
    return CORRELATOR_SUCCESS;
}

// Set clear input
int shift_reg_set_clear(shift_register_t* reg, uint32_t clear) {
    if (reg == NULL || !reg->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    reg->clear_input = clear;
    
    // If clear is active, reset the register
    if (clear) {
        return shift_reg_reset(reg);
    }
    
    return CORRELATOR_SUCCESS;
}

// Set enable input
int shift_reg_set_enable(shift_register_t* reg, uint32_t enable) {
    if (reg == NULL || !reg->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    reg->enable_input = enable;
    return CORRELATOR_SUCCESS;
}

// Get output at specific position
int shift_reg_get_output(shift_register_t* reg, uint32_t position, uint32_t* output) {
    if (reg == NULL || !reg->initialized || output == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    if (position >= reg->length) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    *output = reg->data[position];
    return CORRELATOR_SUCCESS;
}

// Get all outputs
int shift_reg_get_all_outputs(shift_register_t* reg, uint32_t* outputs) {
    if (reg == NULL || !reg->initialized || outputs == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    for (uint32_t i = 0; i < reg->length; i++) {
        outputs[i] = reg->data[i];
    }
    
    return CORRELATOR_SUCCESS;
}

// Get register length
int shift_reg_get_length(shift_register_t* reg) {
    if (reg == NULL || !reg->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    return reg->length;
}

// Get current position
int shift_reg_get_position(shift_register_t* reg) {
    if (reg == NULL || !reg->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    return reg->position;
}

// Parallel load operation
int shift_reg_parallel_load(shift_register_t* reg, uint32_t* data_array, uint32_t count) {
    if (reg == NULL || !reg->initialized || data_array == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    if (count > reg->length) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Load data into register
    for (uint32_t i = 0; i < count; i++) {
        reg->data[i] = data_array[i];
    }
    
    // Clear remaining positions
    for (uint32_t i = count; i < reg->length; i++) {
        reg->data[i] = 0;
    }
    
    reg->position = 0;
    
    return CORRELATOR_SUCCESS;
}

// Serial output operation
int shift_reg_serial_out(shift_register_t* reg, uint32_t* output) {
    if (reg == NULL || !reg->initialized || output == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Output data from the last position
    *output = reg->data[reg->length - 1];
    
    // Shift data to the right
    for (uint32_t i = reg->length - 1; i > 0; i--) {
        reg->data[i] = reg->data[i - 1];
    }
    
    // Clear first position
    reg->data[0] = 0;
    
    return CORRELATOR_SUCCESS;
}

// Rotate left operation
int shift_reg_rotate_left(shift_register_t* reg) {
    if (reg == NULL || !reg->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    if (reg->length == 0) {
        return CORRELATOR_SUCCESS;
    }
    
    // Store the leftmost bit
    uint32_t leftmost = reg->data[0];
    
    // Shift all bits left
    for (uint32_t i = 0; i < reg->length - 1; i++) {
        reg->data[i] = reg->data[i + 1];
    }
    
    // Put the leftmost bit at the rightmost position
    reg->data[reg->length - 1] = leftmost;
    
    return CORRELATOR_SUCCESS;
}

// Rotate right operation
int shift_reg_rotate_right(shift_register_t* reg) {
    if (reg == NULL || !reg->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    if (reg->length == 0) {
        return CORRELATOR_SUCCESS;
    }
    
    // Store the rightmost bit
    uint32_t rightmost = reg->data[reg->length - 1];
    
    // Shift all bits right
    for (uint32_t i = reg->length - 1; i > 0; i--) {
        reg->data[i] = reg->data[i - 1];
    }
    
    // Put the rightmost bit at the leftmost position
    reg->data[0] = rightmost;
    
    return CORRELATOR_SUCCESS;
}

// Check if register is empty
bool shift_reg_is_empty(shift_register_t* reg) {
    if (reg == NULL || !reg->initialized) {
        return true;
    }
    
    for (uint32_t i = 0; i < reg->length; i++) {
        if (reg->data[i] != 0) {
            return false;
        }
    }
    
    return true;
}

// Check if register is full
bool shift_reg_is_full(shift_register_t* reg) {
    if (reg == NULL || !reg->initialized) {
        return false;
    }
    
    for (uint32_t i = 0; i < reg->length; i++) {
        if (reg->data[i] == 0) {
            return false;
        }
    }
    
    return true;
}

// Get register status
int shift_reg_get_status(shift_register_t* reg) {
    if (reg == NULL || !reg->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Return status as bit field
    uint32_t status = 0;
    
    if (reg->clock_input) SET_BIT(status, 0);
    if (reg->data_input) SET_BIT(status, 1);
    if (reg->clear_input) SET_BIT(status, 2);
    if (reg->enable_input) SET_BIT(status, 3);
    if (shift_reg_is_empty(reg)) SET_BIT(status, 4);
    if (shift_reg_is_full(reg)) SET_BIT(status, 5);
    
    return status;
}
