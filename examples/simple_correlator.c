#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "../src/correlator_core.h"
#include "../src/control_logic.h"

// Simple correlator example
int main(void) {
    printf("Simple Photon Correlator Example\n");
    printf("================================\n\n");
    
    // Initialize correlator and control unit
    correlator_core_t correlator;
    control_unit_t control;
    
    if (correlator_init(&correlator) != CORRELATOR_SUCCESS) {
        printf("Error: Failed to initialize correlator\n");
        return -1;
    }
    
    if (control_unit_init(&control) != CORRELATOR_SUCCESS) {
        printf("Error: Failed to initialize control unit\n");
        return -1;
    }
    
    printf("Systems initialized successfully\n");
    
    // Set clock frequency to 1 MHz
    correlator_set_clock_freq(&correlator, CLOCK_1MHZ);
    printf("Clock frequency set to 1 MHz\n");
    
    // Enable control unit
    control_unit_set_enable(&control, 1);
    printf("Control unit enabled\n");
    
    // Start the system
    control_unit_set_start(&control, 1);
    printf("Start signal activated\n");
    
    // Simulate photon detection events
    printf("\nSimulating photon detection events...\n");
    
    for (int cycle = 0; cycle < 50; cycle++) {
        // Generate simulated PMT input (every 5th cycle)
        uint32_t pmt_input = (cycle % 5 == 0) ? 1 : 0;
        uint32_t start_input = (cycle == 0) ? 1 : 0;
        
        // Process input
        correlator_process_input(&correlator, pmt_input, start_input);
        
        // Update control unit
        control_unit_update(&control);
        
        // Print status every 10 cycles
        if (cycle % 10 == 0) {
            printf("Cycle %d: PMT=%u, State=%u\n", 
                   cycle, pmt_input, control_unit_get_state(&control));
        }
        
        // Small delay for visualization
        usleep(10000); // 10ms delay
    }
    
    // Print final correlation data
    printf("\nFinal Correlation Data:\n");
    printf("=======================\n");
    
    for (int i = 0; i < MAX_CHANNELS; i++) {
        uint32_t data;
        if (correlator_read_data(&correlator, &data, i) == CORRELATOR_SUCCESS) {
            printf("Channel %2d: %u\n", i, data);
        }
    }
    
    // Print BCD counter values
    printf("\nBCD Counter Values:\n");
    printf("==================\n");
    printf("Counter 1: %u%u%u%u\n", 
           correlator.bcd_counter1[3], correlator.bcd_counter1[2], 
           correlator.bcd_counter1[1], correlator.bcd_counter1[0]);
    printf("Counter 2: %u%u%u%u\n", 
           correlator.bcd_counter2[3], correlator.bcd_counter2[2], 
           correlator.bcd_counter2[1], correlator.bcd_counter2[0]);
    
    // Print shift register status
    printf("\nShift Register Status:\n");
    printf("======================\n");
    printf("Position: %u\n", correlator.shift_reg_index);
    printf("Data (first 16 bits): ");
    for (int i = 0; i < 16; i++) {
        printf("%u", correlator.shift_register[i]);
    }
    printf("\n");
    
    // Print control unit status
    printf("\nControl Unit Status:\n");
    printf("====================\n");
    printf("State: %u\n", control_unit_get_state(&control));
    printf("Timing Clock: %u\n", control.timing_clock);
    printf("Delay 100µs: %u\n", control.delay_100usec);
    printf("Read Clock: %u\n", control.read_clock);
    printf("Read-in Gate: %u\n", control.read_in_gate);
    
    printf("\nExample completed successfully!\n");
    return 0;
}
