#ifndef RISCV_HEADERS_H
#define RISCV_HEADERS_H

// RISC-V specific headers and definitions
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// RISC-V memory mapped I/O definitions
#define MMIO_BASE 0x10000000
#define UART_BASE (MMIO_BASE + 0x0000)
#define GPIO_BASE (MMIO_BASE + 0x1000)
#define TIMER_BASE (MMIO_BASE + 0x2000)
#define CORRELATOR_BASE (MMIO_BASE + 0x3000)

// Memory access macros for RISC-V
#define READ_REG(addr) (*(volatile uint32_t*)(addr))
#define WRITE_REG(addr, val) (*(volatile uint32_t*)(addr) = (val))

// Bit manipulation macros
#define BIT(n) (1U << (n))
#define SET_BIT(reg, bit) ((reg) |= BIT(bit))
#define CLEAR_BIT(reg, bit) ((reg) &= ~BIT(bit))
#define GET_BIT(reg, bit) (((reg) >> (bit)) & 1U)

// Clock frequency definitions (Hz)
#define CLOCK_1KHZ    1000
#define CLOCK_10KHZ   10000
#define CLOCK_100KHZ  100000
#define CLOCK_1MHZ    1000000

// Photon correlator specific constants
#define MAX_CHANNELS 16
#define SHIFT_REGISTER_LENGTH 64
#define BCD_COUNTER_WIDTH 4
#define CORRELATION_WINDOW_SIZE 1024

// Error codes
#define CORRELATOR_SUCCESS 0
#define CORRELATOR_ERROR_INVALID_PARAM -1
#define CORRELATOR_ERROR_TIMEOUT -2
#define CORRELATOR_ERROR_OVERFLOW -3

#endif // RISCV_HEADERS_H
