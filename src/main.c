#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "correlator_core.h"
#include "shift_register.h"
#include "counters.h"
#include "control_logic.h"

// Global correlator instance
static correlator_core_t g_correlator;
static control_unit_t g_control_unit;

// Function prototypes
void print_correlator_status(void);
void print_help(void);
void run_simulation(void);
void run_test_sequence(void);

int main(int argc, char* argv[]) {
    printf("RISC-V Photon Correlator Simulation\n");
    printf("====================================\n\n");
    
    // Initialize correlator
    if (correlator_init(&g_correlator) != CORRELATOR_SUCCESS) {
        printf("Error: Failed to initialize correlator\n");
        return -1;
    }
    
    // Initialize control unit
    if (control_unit_init(&g_control_unit) != CORRELATOR_SUCCESS) {
        printf("Error: Failed to initialize control unit\n");
        return -1;
    }
    
    printf("Correlator initialized successfully\n");
    print_correlator_status();
    
    // Parse command line arguments
    if (argc > 1) {
        if (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0) {
            print_help();
            return 0;
        } else if (strcmp(argv[1], "--test") == 0 || strcmp(argv[1], "-t") == 0) {
            run_test_sequence();
            return 0;
        } else if (strcmp(argv[1], "--sim") == 0 || strcmp(argv[1], "-s") == 0) {
            run_simulation();
            return 0;
        }
    }
    
    // Interactive mode
    printf("\nInteractive Mode - Type 'help' for commands\n");
    
    char command[256];
    while (1) {
        printf("\n> ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break;
        }
        
        // Remove newline
        command[strcspn(command, "\n")] = 0;
        
        if (strcmp(command, "help") == 0) {
            print_help();
        } else if (strcmp(command, "status") == 0) {
            print_correlator_status();
        } else if (strcmp(command, "reset") == 0) {
            correlator_reset(&g_correlator);
            control_unit_reset(&g_control_unit);
            printf("Correlator reset\n");
        } else if (strcmp(command, "test") == 0) {
            run_test_sequence();
        } else if (strcmp(command, "sim") == 0) {
            run_simulation();
        } else if (strcmp(command, "quit") == 0 || strcmp(command, "exit") == 0) {
            break;
        } else if (strncmp(command, "clock ", 6) == 0) {
            uint32_t freq = atoi(command + 6);
            if (correlator_set_clock_freq(&g_correlator, freq) == CORRELATOR_SUCCESS) {
                printf("Clock frequency set to %u Hz\n", freq);
            } else {
                printf("Error: Invalid clock frequency\n");
            }
        } else if (strncmp(command, "pmt ", 4) == 0) {
            uint32_t pmt = atoi(command + 4);
            uint32_t start = 1; // Assume start signal is active
            if (correlator_process_input(&g_correlator, pmt, start) == CORRELATOR_SUCCESS) {
                printf("PMT input processed: %u\n", pmt);
            } else {
                printf("Error: Failed to process PMT input\n");
            }
        } else if (strncmp(command, "start ", 6) == 0) {
            uint32_t start = atoi(command + 6);
            control_unit_set_start(&g_control_unit, start);
            printf("Start signal set to: %u\n", start);
        } else if (strncmp(command, "stop ", 5) == 0) {
            uint32_t stop = atoi(command + 5);
            control_unit_set_stop(&g_control_unit, stop);
            printf("Stop signal set to: %u\n", stop);
        } else if (strcmp(command, "update") == 0) {
            control_unit_update(&g_control_unit);
            printf("Control unit updated\n");
        } else if (strcmp(command, "data") == 0) {
            printf("Correlation data:\n");
            for (int i = 0; i < MAX_CHANNELS; i++) {
                uint32_t data;
                if (correlator_read_data(&g_correlator, &data, i) == CORRELATOR_SUCCESS) {
                    printf("  Channel %d: %u\n", i, data);
                }
            }
        } else {
            printf("Unknown command: %s\n", command);
            printf("Type 'help' for available commands\n");
        }
    }
    
    printf("Goodbye!\n");
    return 0;
}

// Print correlator status
void print_correlator_status(void) {
    printf("\nCorrelator Status:\n");
    printf("  Initialized: %s\n", g_correlator.initialized ? "Yes" : "No");
    printf("  Running: %s\n", g_correlator.running ? "Yes" : "No");
    printf("  Clock Frequency: %u Hz\n", g_correlator.clock_freq);
    printf("  Clock Period: %u µs\n", correlator_get_clock_period(&g_correlator));
    printf("  Error Code: %d\n", g_correlator.error_code);
    
    printf("\nControl Unit Status:\n");
    printf("  State: %u\n", control_unit_get_state(&g_control_unit));
    printf("  Timing Clock: %u\n", g_control_unit.timing_clock);
    printf("  Delay 100µs: %u\n", g_control_unit.delay_100usec);
    printf("  Read Clock: %u\n", g_control_unit.read_clock);
    printf("  Read-in Gate: %u\n", g_control_unit.read_in_gate);
    printf("  Clear All: %u\n", g_control_unit.clear_all);
    
    printf("\nShift Register Status:\n");
    printf("  Position: %u\n", g_correlator.shift_reg_index);
    printf("  Data: ");
    for (int i = 0; i < 8; i++) { // Show first 8 bits
        printf("%u", g_correlator.shift_register[i]);
    }
    printf("...\n");
    
    printf("\nBCD Counters:\n");
    printf("  Counter 1: %u%u%u%u\n", 
           g_correlator.bcd_counter1[3], g_correlator.bcd_counter1[2], 
           g_correlator.bcd_counter1[1], g_correlator.bcd_counter1[0]);
    printf("  Counter 2: %u%u%u%u\n", 
           g_correlator.bcd_counter2[3], g_correlator.bcd_counter2[2], 
           g_correlator.bcd_counter2[1], g_correlator.bcd_counter2[0]);
}

// Print help information
void print_help(void) {
    printf("\nAvailable Commands:\n");
    printf("  help, h          - Show this help\n");
    printf("  status           - Show correlator status\n");
    printf("  reset            - Reset correlator\n");
    printf("  test             - Run test sequence\n");
    printf("  sim              - Run simulation\n");
    printf("  clock <freq>     - Set clock frequency (Hz)\n");
    printf("  pmt <value>      - Set PMT input (0 or 1)\n");
    printf("  start <value>    - Set start signal (0 or 1)\n");
    printf("  stop <value>     - Set stop signal (0 or 1)\n");
    printf("  update           - Update control unit\n");
    printf("  data             - Show correlation data\n");
    printf("  quit, exit       - Exit program\n");
    printf("\nClock Frequencies:\n");
    printf("  1000    - 1 kHz\n");
    printf("  10000   - 10 kHz\n");
    printf("  100000  - 100 kHz\n");
    printf("  1000000 - 1 MHz\n");
}

// Run simulation
void run_simulation(void) {
    printf("\nRunning Photon Correlator Simulation...\n");
    printf("=======================================\n");
    
    // Set clock frequency to 1 MHz
    correlator_set_clock_freq(&g_correlator, CLOCK_1MHZ);
    printf("Clock frequency set to 1 MHz\n");
    
    // Simulate photon detection events
    printf("\nSimulating photon detection events...\n");
    
    for (int cycle = 0; cycle < 100; cycle++) {
        // Generate random PMT input (simplified)
        uint32_t pmt_input = (cycle % 7 == 0) ? 1 : 0; // Every 7th cycle
        uint32_t start_input = (cycle == 0) ? 1 : 0; // Start at beginning
        
        // Process input
        correlator_process_input(&g_correlator, pmt_input, start_input);
        
        // Update control unit
        control_unit_update(&g_control_unit);
        
        // Print status every 10 cycles
        if (cycle % 10 == 0) {
            printf("Cycle %d: PMT=%u, Start=%u, State=%u\n", 
                   cycle, pmt_input, start_input, control_unit_get_state(&g_control_unit));
        }
    }
    
    // Print final correlation data
    printf("\nFinal Correlation Data:\n");
    for (int i = 0; i < MAX_CHANNELS; i++) {
        uint32_t data;
        if (correlator_read_data(&g_correlator, &data, i) == CORRELATOR_SUCCESS) {
            printf("  Channel %d: %u\n", i, data);
        }
    }
    
    printf("\nSimulation completed\n");
}

// Run test sequence
void run_test_sequence(void) {
    printf("\nRunning Test Sequence...\n");
    printf("========================\n");
    
    // Test 1: Basic initialization
    printf("Test 1: Basic initialization... ");
    if (g_correlator.initialized && g_control_unit.initialized) {
        printf("PASS\n");
    } else {
        printf("FAIL\n");
        return;
    }
    
    // Test 2: Clock frequency setting
    printf("Test 2: Clock frequency setting... ");
    if (correlator_set_clock_freq(&g_correlator, CLOCK_100KHZ) == CORRELATOR_SUCCESS) {
        printf("PASS\n");
    } else {
        printf("FAIL\n");
        return;
    }
    
    // Test 3: Input processing
    printf("Test 3: Input processing... ");
    if (correlator_process_input(&g_correlator, 1, 1) == CORRELATOR_SUCCESS) {
        printf("PASS\n");
    } else {
        printf("FAIL\n");
        return;
    }
    
    // Test 4: Control unit update
    printf("Test 4: Control unit update... ");
    if (control_unit_update(&g_control_unit) == CORRELATOR_SUCCESS) {
        printf("PASS\n");
    } else {
        printf("FAIL\n");
        return;
    }
    
    // Test 5: Data reading
    printf("Test 5: Data reading... ");
    uint32_t data;
    if (correlator_read_data(&g_correlator, &data, 0) == CORRELATOR_SUCCESS) {
        printf("PASS (data=%u)\n", data);
    } else {
        printf("FAIL\n");
        return;
    }
    
    // Test 6: Reset functionality
    printf("Test 6: Reset functionality... ");
    if (correlator_reset(&g_correlator) == CORRELATOR_SUCCESS && 
        control_unit_reset(&g_control_unit) == CORRELATOR_SUCCESS) {
        printf("PASS\n");
    } else {
        printf("FAIL\n");
        return;
    }
    
    printf("\nAll tests passed!\n");
}
