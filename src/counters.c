#include "counters.h"

// Initialize BCD counter
int bcd_counter_init(bcd_counter_t* counter) {
    if (counter == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Initialize all fields
    memset(counter, 0, sizeof(bcd_counter_t));
    
    // Initialize BCD digits
    for (int i = 0; i < BCD_DIGITS; i++) {
        counter->digits[i] = 0;
        counter->load_value[i] = 0;
    }
    
    // Set default control signals
    counter->clock_input = 0;
    counter->clear_input = 0;
    counter->enable_input = 1;  // Enable by default
    counter->load_input = 0;
    counter->carry_out = false;
    
    counter->initialized = true;
    
    return CORRELATOR_SUCCESS;
}

// Reset BCD counter
int bcd_counter_reset(bcd_counter_t* counter) {
    if (counter == NULL || !counter->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Clear all digits
    for (int i = 0; i < BCD_DIGITS; i++) {
        counter->digits[i] = 0;
    }
    
    // Reset control signals
    counter->clock_input = 0;
    counter->clear_input = 0;
    counter->enable_input = 1;
    counter->load_input = 0;
    counter->carry_out = false;
    
    return CORRELATOR_SUCCESS;
}

// Increment BCD counter
int bcd_counter_increment(bcd_counter_t* counter) {
    if (counter == NULL || !counter->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Check if clear signal is active
    if (counter->clear_input) {
        return bcd_counter_reset(counter);
    }
    
    // Check if enable signal is active
    if (!counter->enable_input) {
        return CORRELATOR_SUCCESS; // No operation when disabled
    }
    
    // Check if load signal is active
    if (counter->load_input) {
        for (int i = 0; i < BCD_DIGITS; i++) {
            counter->digits[i] = counter->load_value[i];
        }
        counter->carry_out = false;
        return CORRELATOR_SUCCESS;
    }
    
    // Check if clock signal is active (rising edge)
    if (counter->clock_input) {
        // Increment from rightmost digit
        counter->digits[0]++;
        counter->carry_out = false;
        
        // Handle BCD carry propagation
        for (int i = 0; i < BCD_DIGITS; i++) {
            if (counter->digits[i] > BCD_MAX_DIGIT) {
                counter->digits[i] = 0;
                if (i < BCD_DIGITS - 1) {
                    counter->digits[i + 1]++;
                } else {
                    counter->carry_out = true; // Overflow
                }
            } else {
                break; // No more carries needed
            }
        }
    }
    
    return CORRELATOR_SUCCESS;
}

// Decrement BCD counter
int bcd_counter_decrement(bcd_counter_t* counter) {
    if (counter == NULL || !counter->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Check if clear signal is active
    if (counter->clear_input) {
        return bcd_counter_reset(counter);
    }
    
    // Check if enable signal is active
    if (!counter->enable_input) {
        return CORRELATOR_SUCCESS; // No operation when disabled
    }
    
    // Check if load signal is active
    if (counter->load_input) {
        for (int i = 0; i < BCD_DIGITS; i++) {
            counter->digits[i] = counter->load_value[i];
        }
        counter->carry_out = false;
        return CORRELATOR_SUCCESS;
    }
    
    // Check if clock signal is active (rising edge)
    if (counter->clock_input) {
        // Decrement from rightmost digit
        if (counter->digits[0] > 0) {
            counter->digits[0]--;
        } else {
            // Borrow needed
            for (int i = 0; i < BCD_DIGITS; i++) {
                if (counter->digits[i] > 0) {
                    counter->digits[i]--;
                    // Set all lower digits to 9
                    for (int j = i - 1; j >= 0; j--) {
                        counter->digits[j] = BCD_MAX_DIGIT;
                    }
                    break;
                } else if (i == BCD_DIGITS - 1) {
                    // Underflow - set to 0
                    for (int j = 0; j < BCD_DIGITS; j++) {
                        counter->digits[j] = 0;
                    }
                    counter->carry_out = true;
                }
            }
        }
    }
    
    return CORRELATOR_SUCCESS;
}

// Set clock input for BCD counter
int bcd_counter_set_clock(bcd_counter_t* counter, uint32_t clock) {
    if (counter == NULL || !counter->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    counter->clock_input = clock;
    return CORRELATOR_SUCCESS;
}

// Set clear input for BCD counter
int bcd_counter_set_clear(bcd_counter_t* counter, uint32_t clear) {
    if (counter == NULL || !counter->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    counter->clear_input = clear;
    
    // If clear is active, reset the counter
    if (clear) {
        return bcd_counter_reset(counter);
    }
    
    return CORRELATOR_SUCCESS;
}

// Set enable input for BCD counter
int bcd_counter_set_enable(bcd_counter_t* counter, uint32_t enable) {
    if (counter == NULL || !counter->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    counter->enable_input = enable;
    return CORRELATOR_SUCCESS;
}

// Set load input for BCD counter
int bcd_counter_set_load(bcd_counter_t* counter, uint32_t load, uint32_t* value) {
    if (counter == NULL || !counter->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    counter->load_input = load;
    
    if (value != NULL) {
        for (int i = 0; i < BCD_DIGITS; i++) {
            counter->load_value[i] = value[i];
        }
    }
    
    return CORRELATOR_SUCCESS;
}

// Get BCD counter value
int bcd_counter_get_value(bcd_counter_t* counter, uint32_t* value) {
    if (counter == NULL || !counter->initialized || value == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    *value = bcd_to_binary(counter->digits, BCD_DIGITS);
    return CORRELATOR_SUCCESS;
}

// Get specific BCD digit
int bcd_counter_get_digit(bcd_counter_t* counter, uint32_t position, uint32_t* digit) {
    if (counter == NULL || !counter->initialized || digit == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    if (position >= BCD_DIGITS) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    *digit = counter->digits[position];
    return CORRELATOR_SUCCESS;
}

// Get carry output
int bcd_counter_get_carry(bcd_counter_t* counter, bool* carry) {
    if (counter == NULL || !counter->initialized || carry == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    *carry = counter->carry_out;
    return CORRELATOR_SUCCESS;
}

// Get BCD counter status
int bcd_counter_get_status(bcd_counter_t* counter) {
    if (counter == NULL || !counter->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Return status as bit field
    uint32_t status = 0;
    
    if (counter->clock_input) SET_BIT(status, 0);
    if (counter->clear_input) SET_BIT(status, 1);
    if (counter->enable_input) SET_BIT(status, 2);
    if (counter->load_input) SET_BIT(status, 3);
    if (counter->carry_out) SET_BIT(status, 4);
    
    return status;
}

// Initialize binary counter
int binary_counter_init(binary_counter_t* counter, uint32_t max_val) {
    if (counter == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Initialize all fields
    memset(counter, 0, sizeof(binary_counter_t));
    
    // Set maximum value
    counter->max_value = max_val;
    counter->value = 0;
    counter->load_value = 0;
    
    // Set default control signals
    counter->clock_input = 0;
    counter->clear_input = 0;
    counter->enable_input = 1;  // Enable by default
    counter->load_input = 0;
    counter->carry_out = false;
    
    counter->initialized = true;
    
    return CORRELATOR_SUCCESS;
}

// Reset binary counter
int binary_counter_reset(binary_counter_t* counter) {
    if (counter == NULL || !counter->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    counter->value = 0;
    counter->carry_out = false;
    
    // Reset control signals
    counter->clock_input = 0;
    counter->clear_input = 0;
    counter->enable_input = 1;
    counter->load_input = 0;
    
    return CORRELATOR_SUCCESS;
}

// Increment binary counter
int binary_counter_increment(binary_counter_t* counter) {
    if (counter == NULL || !counter->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Check if clear signal is active
    if (counter->clear_input) {
        return binary_counter_reset(counter);
    }
    
    // Check if enable signal is active
    if (!counter->enable_input) {
        return CORRELATOR_SUCCESS; // No operation when disabled
    }
    
    // Check if load signal is active
    if (counter->load_input) {
        counter->value = counter->load_value;
        counter->carry_out = false;
        return CORRELATOR_SUCCESS;
    }
    
    // Check if clock signal is active (rising edge)
    if (counter->clock_input) {
        if (counter->value < counter->max_value) {
            counter->value++;
            counter->carry_out = false;
        } else {
            counter->value = 0; // Wrap around
            counter->carry_out = true; // Overflow
        }
    }
    
    return CORRELATOR_SUCCESS;
}

// Decrement binary counter
int binary_counter_decrement(binary_counter_t* counter) {
    if (counter == NULL || !counter->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Check if clear signal is active
    if (counter->clear_input) {
        return binary_counter_reset(counter);
    }
    
    // Check if enable signal is active
    if (!counter->enable_input) {
        return CORRELATOR_SUCCESS; // No operation when disabled
    }
    
    // Check if load signal is active
    if (counter->load_input) {
        counter->value = counter->load_value;
        counter->carry_out = false;
        return CORRELATOR_SUCCESS;
    }
    
    // Check if clock signal is active (rising edge)
    if (counter->clock_input) {
        if (counter->value > 0) {
            counter->value--;
            counter->carry_out = false;
        } else {
            counter->value = counter->max_value; // Wrap around
            counter->carry_out = true; // Underflow
        }
    }
    
    return CORRELATOR_SUCCESS;
}

// Set clock input for binary counter
int binary_counter_set_clock(binary_counter_t* counter, uint32_t clock) {
    if (counter == NULL || !counter->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    counter->clock_input = clock;
    return CORRELATOR_SUCCESS;
}

// Set clear input for binary counter
int binary_counter_set_clear(binary_counter_t* counter, uint32_t clear) {
    if (counter == NULL || !counter->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    counter->clear_input = clear;
    
    // If clear is active, reset the counter
    if (clear) {
        return binary_counter_reset(counter);
    }
    
    return CORRELATOR_SUCCESS;
}

// Set enable input for binary counter
int binary_counter_set_enable(binary_counter_t* counter, uint32_t enable) {
    if (counter == NULL || !counter->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    counter->enable_input = enable;
    return CORRELATOR_SUCCESS;
}

// Set load input for binary counter
int binary_counter_set_load(binary_counter_t* counter, uint32_t load, uint32_t value) {
    if (counter == NULL || !counter->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    counter->load_input = load;
    counter->load_value = value;
    
    return CORRELATOR_SUCCESS;
}

// Get binary counter value
int binary_counter_get_value(binary_counter_t* counter, uint32_t* value) {
    if (counter == NULL || !counter->initialized || value == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    *value = counter->value;
    return CORRELATOR_SUCCESS;
}

// Get carry output for binary counter
int binary_counter_get_carry(binary_counter_t* counter, bool* carry) {
    if (counter == NULL || !counter->initialized || carry == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    *carry = counter->carry_out;
    return CORRELATOR_SUCCESS;
}

// Get binary counter status
int binary_counter_get_status(binary_counter_t* counter) {
    if (counter == NULL || !counter->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Return status as bit field
    uint32_t status = 0;
    
    if (counter->clock_input) SET_BIT(status, 0);
    if (counter->clear_input) SET_BIT(status, 1);
    if (counter->enable_input) SET_BIT(status, 2);
    if (counter->load_input) SET_BIT(status, 3);
    if (counter->carry_out) SET_BIT(status, 4);
    
    return status;
}

// Initialize counter array
int counter_array_init(counter_array_t* array, uint32_t channel_count) {
    if (array == NULL || channel_count == 0 || channel_count > MAX_CHANNELS) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Initialize all fields
    memset(array, 0, sizeof(counter_array_t));
    
    array->channel_count = channel_count;
    array->global_clear = 0;
    array->global_enable = 1; // Enable by default
    
    // Initialize all counters
    for (uint32_t i = 0; i < channel_count; i++) {
        binary_counter_init(&array->counters[i], MAX_COUNTER_VALUE);
    }
    
    array->initialized = true;
    
    return CORRELATOR_SUCCESS;
}

// Reset counter array
int counter_array_reset(counter_array_t* array) {
    if (array == NULL || !array->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Reset all counters
    for (uint32_t i = 0; i < array->channel_count; i++) {
        binary_counter_reset(&array->counters[i]);
    }
    
    array->global_clear = 0;
    array->global_enable = 1;
    
    return CORRELATOR_SUCCESS;
}

// Increment specific counter in array
int counter_array_increment(counter_array_t* array, uint32_t channel) {
    if (array == NULL || !array->initialized || channel >= array->channel_count) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Check global enable
    if (!array->global_enable) {
        return CORRELATOR_SUCCESS;
    }
    
    // Check global clear
    if (array->global_clear) {
        return counter_array_reset(array);
    }
    
    // Increment specific counter
    return binary_counter_increment(&array->counters[channel]);
}

// Set clock for specific counter
int counter_array_set_clock(counter_array_t* array, uint32_t channel, uint32_t clock) {
    if (array == NULL || !array->initialized || channel >= array->channel_count) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    return binary_counter_set_clock(&array->counters[channel], clock);
}

// Set clear for specific counter
int counter_array_set_clear(counter_array_t* array, uint32_t channel, uint32_t clear) {
    if (array == NULL || !array->initialized || channel >= array->channel_count) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    return binary_counter_set_clear(&array->counters[channel], clear);
}

// Set enable for specific counter
int counter_array_set_enable(counter_array_t* array, uint32_t channel, uint32_t enable) {
    if (array == NULL || !array->initialized || channel >= array->channel_count) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    return binary_counter_set_enable(&array->counters[channel], enable);
}

// Get value from specific counter
int counter_array_get_value(counter_array_t* array, uint32_t channel, uint32_t* value) {
    if (array == NULL || !array->initialized || channel >= array->channel_count || value == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    return binary_counter_get_value(&array->counters[channel], value);
}

// Get all counter values
int counter_array_get_all_values(counter_array_t* array, uint32_t* values) {
    if (array == NULL || !array->initialized || values == NULL) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    for (uint32_t i = 0; i < array->channel_count; i++) {
        binary_counter_get_value(&array->counters[i], &values[i]);
    }
    
    return CORRELATOR_SUCCESS;
}

// Global clear for counter array
int counter_array_global_clear(counter_array_t* array) {
    if (array == NULL || !array->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    array->global_clear = 1;
    return counter_array_reset(array);
}

// Global enable for counter array
int counter_array_global_enable(counter_array_t* array, uint32_t enable) {
    if (array == NULL || !array->initialized) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    array->global_enable = enable;
    return CORRELATOR_SUCCESS;
}

// Convert BCD to binary
uint32_t bcd_to_binary(uint32_t* bcd_digits, uint32_t digit_count) {
    if (bcd_digits == NULL || digit_count == 0) {
        return 0;
    }
    
    uint32_t result = 0;
    uint32_t multiplier = 1;
    
    for (uint32_t i = 0; i < digit_count; i++) {
        result += bcd_digits[i] * multiplier;
        multiplier *= 10;
    }
    
    return result;
}

// Convert binary to BCD
int binary_to_bcd(uint32_t binary_value, uint32_t* bcd_digits, uint32_t digit_count) {
    if (bcd_digits == NULL || digit_count == 0) {
        return CORRELATOR_ERROR_INVALID_PARAM;
    }
    
    // Clear BCD digits
    for (uint32_t i = 0; i < digit_count; i++) {
        bcd_digits[i] = 0;
    }
    
    // Convert binary to BCD
    uint32_t value = binary_value;
    uint32_t digit_index = 0;
    
    while (value > 0 && digit_index < digit_count) {
        bcd_digits[digit_index] = value % 10;
        value /= 10;
        digit_index++;
    }
    
    return CORRELATOR_SUCCESS;
}

// Check if BCD digit is valid
bool is_valid_bcd_digit(uint32_t digit) {
    return digit <= BCD_MAX_DIGIT;
}

// Check if BCD number is valid
bool is_valid_bcd_number(uint32_t* digits, uint32_t count) {
    if (digits == NULL || count == 0) {
        return false;
    }
    
    for (uint32_t i = 0; i < count; i++) {
        if (!is_valid_bcd_digit(digits[i])) {
            return false;
        }
    }
    
    return true;
}
