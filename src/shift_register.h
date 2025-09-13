#ifndef SHIFT_REGISTER_H
#define SHIFT_REGISTER_H

#include "../include/riscv_headers.h"

// Shift register configuration
#define MAX_SHIFT_REG_LENGTH 128
#define DEFAULT_SHIFT_LENGTH 64

// Shift register structure
typedef struct {
    uint32_t data[MAX_SHIFT_REG_LENGTH];  // Shift register data
    uint32_t length;                      // Current length of shift register
    uint32_t position;                    // Current position (head)
    uint32_t clock_input;                 // Clock input signal
    uint32_t data_input;                  // Data input signal
    uint32_t clear_input;                 // Clear input signal
    uint32_t enable_input;                // Enable input signal
    bool initialized;                     // Initialization status
} shift_register_t;

// Function prototypes
int shift_reg_init(shift_register_t* reg, uint32_t length);
int shift_reg_reset(shift_register_t* reg);
int shift_reg_shift(shift_register_t* reg, uint32_t data_in);
int shift_reg_set_clock(shift_register_t* reg, uint32_t clock);
int shift_reg_set_data(shift_register_t* reg, uint32_t data);
int shift_reg_set_clear(shift_register_t* reg, uint32_t clear);
int shift_reg_set_enable(shift_register_t* reg, uint32_t enable);
int shift_reg_get_output(shift_register_t* reg, uint32_t position, uint32_t* output);
int shift_reg_get_all_outputs(shift_register_t* reg, uint32_t* outputs);
int shift_reg_get_length(shift_register_t* reg);
int shift_reg_get_position(shift_register_t* reg);

// Advanced shift register operations
int shift_reg_parallel_load(shift_register_t* reg, uint32_t* data_array, uint32_t count);
int shift_reg_serial_out(shift_register_t* reg, uint32_t* output);
int shift_reg_rotate_left(shift_register_t* reg);
int shift_reg_rotate_right(shift_register_t* reg);

// Status and control functions
bool shift_reg_is_empty(shift_register_t* reg);
bool shift_reg_is_full(shift_register_t* reg);
int shift_reg_get_status(shift_register_t* reg);

#endif // SHIFT_REGISTER_H
