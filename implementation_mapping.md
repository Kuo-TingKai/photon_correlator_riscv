# RISC-V Photon Correlator - 實現對應圖

## 硬體電路與軟體實現對應表

| 硬體組件 | 軟體實現 | 檔案位置 | 功能描述 |
|---------|---------|---------|---------|
| **PMT Input** | `correlator.pmt_input` | `correlator_core.c` | 光電倍增管輸入信號 |
| **Start Signal** | `correlator.start_signal` | `correlator_core.c` | 開始信號 |
| **Clock Select** | `correlator.clock_freq` | `correlator_core.c` | 時鐘頻率選擇 |
| **Flip-Flop (FF)** | `correlator.delay_100usec` | `correlator_core.c` | 100µs延遲觸發器 |
| **Shift Register** | `shift_register_t` | `shift_register.c/h` | 64位延遲線 |
| **BCD Counter 1-6** | `bcd_counter_t` | `counters.c/h` | 6個BCD計數器 |
| **Binary Counters** | `binary_counter_t` | `counters.c/h` | 16通道二進位計數器 |
| **AND Gates** | `correlator_calculate_correlation()` | `correlator_core.c` | 相關計算邏輯 |
| **Multiplexer** | `correlator_interface_to_8085()` | `correlator_core.c` | 多工器邏輯 |
| **RAM (1024x1)** | `correlator.correlation_data[]` | `correlator_core.c` | 相關數據存儲 |
| **Port B** | `correlator.address_registers[]` | `correlator_core.c` | 8085介面 |
| **Control Unit** | `control_unit_t` | `control_logic.c/h` | 時序控制單元 |
| **Clock Generator** | `clock_generator_t` | `control_logic.c/h` | 時鐘產生器 |
| **State Machine** | `control_state_t` | `control_logic.c/h` | 狀態機 |

## 電路圖對應實現

### Fig. 7.6 實現對應

```c
// PMT Input 和 Start Signal 處理
int correlator_process_input(correlator_core_t* correlator, 
                           uint32_t pmt_input, uint32_t start_input) {
    correlator->pmt_input = pmt_input;
    correlator->start_signal = start_input;
    
    // 實現 AND 閘邏輯
    if (start_input && !correlator->delay_100usec) {
        correlator->delay_100usec = 1;
        correlator->running = true;
    }
    
    // 更新移位暫存器
    correlator_update_shift_register(correlator);
    
    return CORRELATOR_SUCCESS;
}

// 時鐘選擇實現
int correlator_select_clock(correlator_core_t* correlator, uint32_t clock_select) {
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
```

### Fig. 7.4 實現對應

```c
// 1/0 Clipping Box 實現
int correlator_calculate_correlation(correlator_core_t* correlator) {
    for (int i = 0; i < MAX_CHANNELS; i++) {
        if (i < SHIFT_REGISTER_LENGTH) {
            // 相關計算 = 當前輸入 AND 延遲輸入
            correlator->correlation_data[i] = 
                correlator->pmt_input & correlator->shift_register[i];
        }
    }
    return CORRELATOR_SUCCESS;
}

// 多工器實現
int correlator_interface_to_8085(correlator_core_t* correlator, uint32_t* port_b_data) {
    *port_b_data = 0;
    
    // 組合所有通道的數據
    for (int i = 0; i < MAX_CHANNELS; i++) {
        if (correlator->correlation_data[i]) {
            SET_BIT(*port_b_data, i);
        }
    }
    
    return CORRELATOR_SUCCESS;
}
```

### Fig. 7.8 實現對應

```c
// 檢測系統模擬
int control_unit_update(control_unit_t* control) {
    // 更新時鐘產生器
    clock_gen_update(&control->clock_gen);
    
    // 更新狀態機
    state_machine_update(control);
    
    // 產生時序信號
    timing_generate_1usec_clock(control);
    timing_generate_100usec_delay(control);
    timing_generate_read_clock(control);
    timing_generate_read_in_gate(control);
    
    return CORRELATOR_SUCCESS;
}
```

### Fig. 7.5 實現對應

```c
// BCD 計數器實現
int bcd_counter_increment(bcd_counter_t* counter) {
    if (counter->clock_input) {
        counter->digits[0]++;
        counter->carry_out = false;
        
        // 處理 BCD 進位傳播
        for (int i = 0; i < BCD_DIGITS; i++) {
            if (counter->digits[i] > BCD_MAX_DIGIT) {
                counter->digits[i] = 0;
                if (i < BCD_DIGITS - 1) {
                    counter->digits[i + 1]++;
                } else {
                    counter->carry_out = true; // 溢位
                }
            } else {
                break;
            }
        }
    }
    return CORRELATOR_SUCCESS;
}
```

## 信號流對應圖

```
硬體信號流                   軟體實現
=============               ============

PMT Input          ------>  correlator.pmt_input
Start Signal       ------>  correlator.start_signal
Clock Select       ------>  correlator.clock_freq
Clock Output       ------>  control.timing_clock
100µs Delay        ------>  correlator.delay_100usec
Shift Register     ------>  shift_register_t
BCD Counters       ------>  bcd_counter_t[6]
Binary Counters    ------>  binary_counter_t[16]
AND Gates          ------>  correlator_calculate_correlation()
Multiplexer        ------>  correlator_interface_to_8085()
RAM Storage        ------>  correlator.correlation_data[]
Port B Output      ------>  correlator.address_registers[]
Control Unit       ------>  control_unit_t
State Machine      ------>  state_machine_update()
```

## 時序對應

```
硬體時序                    軟體時序
=========                   =========

1µs Clock Pulse    ------>  timing_generate_1usec_clock()
100µs Delay        ------>  timing_generate_100usec_delay()
Read Clock         ------>  timing_generate_read_clock()
Read-in Gate       ------>  timing_generate_read_in_gate()
Clear All          ------>  correlator_set_clear()
Enable Signal      ------>  control_unit_set_enable()
```

## 狀態對應

```
硬體狀態                    軟體狀態
=========                   =========

IDLE               ------>  CONTROL_STATE_IDLE
START              ------>  CONTROL_STATE_START
RUNNING            ------>  CONTROL_STATE_RUNNING
DELAY              ------>  CONTROL_STATE_DELAY
READ               ------>  CONTROL_STATE_READ
STOP               ------>  CONTROL_STATE_STOP
ERROR              ------>  CONTROL_STATE_ERROR
```

## 記憶體映射對應

```c
// RISC-V 記憶體映射 I/O
#define MMIO_BASE 0x10000000
#define UART_BASE (MMIO_BASE + 0x0000)
#define GPIO_BASE (MMIO_BASE + 0x1000)
#define TIMER_BASE (MMIO_BASE + 0x2000)
#define CORRELATOR_BASE (MMIO_BASE + 0x3000)

// 硬體暫存器對應
#define READ_REG(addr) (*(volatile uint32_t*)(addr))
#define WRITE_REG(addr, val) (*(volatile uint32_t*)(addr) = (val))
```

這個對應表展示了硬體電路組件與軟體實現之間的完整對應關係，幫助理解程式碼如何模擬實際的硬體電路。
