# RISC-V Photon Correlator - 電路架構圖

## 1. 整體系統架構圖

```mermaid
graph TB
    subgraph "Input Section"
        PMT[PMT Input<br/>光電倍增管輸入]
        START[Start Signal<br/>開始信號]
        CLK_SEL[Clock Select<br/>時鐘選擇]
    end
    
    subgraph "Clock Generation"
        CLK_GEN[Clock Generator<br/>時鐘產生器]
        CLK_1KHZ[1 kHz]
        CLK_10KHZ[10 kHz]
        CLK_100KHZ[100 kHz]
        CLK_1MHZ[1 MHz]
    end
    
    subgraph "Control Logic"
        CTRL[Control Unit<br/>控制單元]
        STATE[State Machine<br/>狀態機]
        TIMING[Timing Control<br/>時序控制]
    end
    
    subgraph "Data Processing"
        SHIFT_REG[Shift Register<br/>移位暫存器<br/>64-bit Delay Line]
        BCD_CNT[BCD Counters<br/>BCD計數器<br/>6個計數器]
        BIN_CNT[Binary Counters<br/>二進位計數器<br/>16通道]
    end
    
    subgraph "Correlation Logic"
        CORR[Correlation Engine<br/>相關計算引擎]
        AND_GATES[AND Gates<br/>AND閘]
        MUX[Multiplexer<br/>多工器]
    end
    
    subgraph "Output Interface"
        RAM[RAM<br/>1024 x 1]
        PORT_B[Port B<br/>8085介面]
        DISPLAY[Display<br/>顯示器]
    end
    
    PMT --> SHIFT_REG
    START --> CTRL
    CLK_SEL --> CLK_GEN
    CLK_GEN --> CLK_1KHZ
    CLK_GEN --> CLK_10KHZ
    CLK_GEN --> CLK_100KHZ
    CLK_GEN --> CLK_1MHZ
    
    CTRL --> STATE
    CTRL --> TIMING
    TIMING --> SHIFT_REG
    TIMING --> BCD_CNT
    TIMING --> BIN_CNT
    
    SHIFT_REG --> BCD_CNT
    SHIFT_REG --> BIN_CNT
    SHIFT_REG --> AND_GATES
    
    BCD_CNT --> CORR
    BIN_CNT --> CORR
    AND_GATES --> CORR
    
    CORR --> MUX
    MUX --> RAM
    MUX --> PORT_B
    MUX --> DISPLAY
```

## 2. 微處理器基數位光子相關器 (Fig. 7.6)

```mermaid
graph TB
    subgraph "Input & Clock"
        PMT_IN[PMT Input]
        START_IN[Start Input]
        FF[Flip-Flop]
        CLK_SW[Clock Switch]
        CLK_OUT[CLK Output]
    end
    
    subgraph "Counter Dexselect Logic"
        CNT_4017[4017 Counter]
        APERTURE[Aperture Window Select]
        AND1[AND Gate]
    end
    
    subgraph "Data Processing"
        SHIFT_REG[Shift Register]
        LATCH1[Latch 4043 #1]
        LATCH2[Latch 4043 #2]
        GATE1[4081 Gates #1]
        GATE2[4081 Gates #2]
    end
    
    subgraph "Output & Interface"
        COUNTER_ARRAY[Counter Array]
        MUX[Multiplexer]
        PORT_B[Port B]
        INT_8085[Interface to 8085]
    end
    
    PMT_IN --> FF
    START_IN --> FF
    FF --> AND1
    CLK_SW --> AND1
    AND1 --> CLK_OUT
    
    CLK_OUT --> CNT_4017
    APERTURE --> AND1
    AND1 --> SHIFT_REG
    
    PMT_IN --> SHIFT_REG
    SHIFT_REG --> LATCH1
    SHIFT_REG --> LATCH2
    LATCH1 --> GATE1
    LATCH2 --> GATE2
    
    GATE1 --> COUNTER_ARRAY
    GATE2 --> COUNTER_ARRAY
    COUNTER_ARRAY --> MUX
    COUNTER_ARRAY --> INT_8085
    MUX --> PORT_B
```

## 3. 數位相關器概要 (Fig. 7.4)

```mermaid
graph TB
    subgraph "Input Processing"
        INPUT1[Input 1]
        INPUT2[Input 2]
        CLIP[1/0 Clipping Box]
        SHIFT_REG[Shift Register]
        STROBE[Strobing]
        CLK_COMPLEX[Clock Complex]
    end
    
    subgraph "Correlation Channels"
        CH1[Channel 1]
        CH2[Channel 2]
        CH3[Channel 3]
        CH16[Channel 16]
        MUX15[15.1 Mux]
        MUX16[16.1 Mux]
    end
    
    subgraph "Control & Memory"
        CTRL[Control Block]
        WCP_RCP[WCP/RCP Control]
        RAM[1024 x 1 RAM]
    end
    
    subgraph "Display"
        CORR_DISP[Correlation Display<br/>Octal]
        CH_DISP[Channel No. Display]
        DRIVER[Driver Decoders]
    end
    
    INPUT1 --> CLIP
    CLIP --> SHIFT_REG
    INPUT2 --> AND_GATES
    SHIFT_REG --> AND_GATES
    STROBE --> CLK_COMPLEX
    CLK_COMPLEX --> SHIFT_REG
    
    AND_GATES --> CH1
    CH1 --> MUX15
    CH16 --> MUX16
    
    CTRL --> RAM
    WCP_RCP --> RAM
    MUX15 --> DRIVER
    MUX16 --> DRIVER
    DRIVER --> CORR_DISP
    DRIVER --> CH_DISP
```

## 4. 實驗設置和電子相關器 (Fig. 7.8)

```mermaid
graph TB
    subgraph "Light Source"
        LASER[Laser]
        FILTER[Filter]
        MONITOR[Monitor Tube]
        CTRL_AMP[Control Amp]
    end
    
    subgraph "Detection System"
        BEAM_SPLIT[Beam Splitter]
        DET1[Detector 1]
        DET2[Detector 2]
        AMP1[Amp 1]
        AMP2[Amp 2]
        DISC1[Disc 1]
        DISC2[Disc 2]
    end
    
    subgraph "Correlator"
        CLOCK[Clock]
        NAND[Nand Gate]
        MON_CNT[Monitor Counter]
        NOR[Nor Gate]
        BCD1[BCD Counter 1]
        BCD2[BCD Counter 2]
        AND[And Gate]
        SHIFT_REG[Shift Register]
        DECODER[Decoder]
        COUNTER[Counter]
        DELAY[Delay]
    end
    
    LASER --> FILTER
    FILTER --> BEAM_SPLIT
    FILTER --> MONITOR
    MONITOR --> CTRL_AMP
    
    BEAM_SPLIT --> DET1
    BEAM_SPLIT --> DET2
    DET1 --> AMP1
    DET2 --> AMP2
    AMP1 --> DISC1
    AMP2 --> DISC2
    
    DISC1 --> NAND
    DISC2 --> AND
    CLOCK --> NAND
    NAND --> MON_CNT
    MON_CNT --> NOR
    NOR --> BCD1
    NOR --> BCD2
    BCD1 --> AND
    BCD2 --> AND
    AND --> SHIFT_REG
    SHIFT_REG --> DECODER
    DECODER --> COUNTER
    COUNTER --> DELAY
```

## 5. 相關器概要 (Fig. 7.5)

```mermaid
graph TB
    subgraph "Timing Generation"
        CLK_1US[1 µsec Clock]
        NAND1[NAND Gate 1]
        NAND2[NAND Gate 2]
        DELAY_100[100 µsec Delay]
        AND1[AND Gate 1]
        FF[Flip-Flop]
    end
    
    subgraph "Input Processing"
        INPUT1[Input 1<br/>Start Pulse]
        INPUT2[Input 2]
        AND2[AND Gate 2]
        SHIFT_REG[Shift Register]
        NOR[NOR Gate]
    end
    
    subgraph "BCD Counters"
        BCD1[BCD Counter 1]
        BCD2[BCD Counter 2]
        BCD3[BCD Counter 3]
        BCD4[BCD Counter 4]
        BCD5[BCD Counter 5]
        BCD6[BCD Counter 6]
    end
    
    subgraph "Output Interface"
        CONN_PINS[Connector Pins]
        ANALYZER[Multichannel Analyzer]
        READ_CLK[Read Clock]
        READ_GATE[Read-in Gate]
    end
    
    CLK_1US --> NAND1
    NAND1 --> NAND2
    NAND2 --> DELAY_100
    DELAY_100 --> AND1
    INPUT1 --> AND1
    AND1 --> FF
    
    INPUT2 --> AND2
    DELAY_100 --> AND2
    AND2 --> SHIFT_REG
    FF --> NOR
    NOR --> BCD1
    NOR --> BCD2
    SHIFT_REG --> BCD1
    SHIFT_REG --> BCD2
    
    BCD1 --> CONN_PINS
    BCD2 --> CONN_PINS
    CONN_PINS --> ANALYZER
    
    READ_CLK --> READ_GATE
    READ_GATE --> ANALYZER
```

## 6. 軟體架構對應圖

```mermaid
graph TB
    subgraph "Application Layer"
        MAIN[main.c<br/>主程式]
        INTERACTIVE[Interactive Mode<br/>互動模式]
        SIMULATION[Simulation Mode<br/>模擬模式]
        TEST[Test Mode<br/>測試模式]
    end
    
    subgraph "Core Modules"
        CORRELATOR[correlator_core.c/h<br/>相關器核心]
        SHIFT_REG[shift_register.c/h<br/>移位暫存器]
        COUNTERS[counters.c/h<br/>計數器]
        CONTROL[control_logic.c/h<br/>控制邏輯]
    end
    
    subgraph "Hardware Abstraction"
        RISC_HEADERS[riscv_headers.h<br/>RISC-V標頭]
        MMIO[Memory Mapped I/O<br/>記憶體映射I/O]
        CLOCK_DEF[Clock Definitions<br/>時鐘定義]
    end
    
    subgraph "Test Framework"
        TEST_SUITE[test_correlator.c<br/>測試套件]
        TEST_VECTORS[test_vectors.h<br/>測試向量]
        EXAMPLES[examples/<br/>範例程式]
    end
    
    MAIN --> CORRELATOR
    MAIN --> CONTROL
    INTERACTIVE --> MAIN
    SIMULATION --> MAIN
    TEST --> MAIN
    
    CORRELATOR --> SHIFT_REG
    CORRELATOR --> COUNTERS
    CONTROL --> CORRELATOR
    
    SHIFT_REG --> RISC_HEADERS
    COUNTERS --> RISC_HEADERS
    CONTROL --> RISC_HEADERS
    CORRELATOR --> RISC_HEADERS
    
    RISC_HEADERS --> MMIO
    RISC_HEADERS --> CLOCK_DEF
    
    TEST_SUITE --> CORRELATOR
    TEST_SUITE --> SHIFT_REG
    TEST_SUITE --> COUNTERS
    TEST_SUITE --> CONTROL
    TEST_VECTORS --> TEST_SUITE
    EXAMPLES --> CORRELATOR
```

## 7. 數據流圖

```mermaid
flowchart LR
    subgraph "Input Stage"
        A[PMT Signal] --> B[Start Signal]
        B --> C[Clock Selection]
    end
    
    subgraph "Processing Stage"
        C --> D[Shift Register<br/>Delay Line]
        D --> E[BCD Counters]
        D --> F[Binary Counters]
        E --> G[Correlation Logic]
        F --> G
    end
    
    subgraph "Output Stage"
        G --> H[Multiplexer]
        H --> I[RAM Storage]
        H --> J[Port B Interface]
        H --> K[Display Output]
    end
    
    subgraph "Control Stage"
        L[Control Unit] --> D
        L --> E
        L --> F
        L --> G
    end
```

## 8. 時序圖

```mermaid
sequenceDiagram
    participant PMT as PMT Input
    participant START as Start Signal
    participant CLK as Clock
    participant SHIFT as Shift Register
    participant BCD as BCD Counters
    participant CORR as Correlation
    
    PMT->>START: Photon Detection
    START->>CLK: Start Signal
    CLK->>SHIFT: Clock Pulse
    SHIFT->>BCD: Shift Data
    BCD->>CORR: Count Values
    CORR->>CORR: Calculate Correlation
    
    loop Every Clock Cycle
        PMT->>SHIFT: New Data
        SHIFT->>BCD: Update Counters
        BCD->>CORR: Update Correlation
    end
```

這些圖表展示了：

1. **整體系統架構** - 完整的系統組件和連接
2. **微處理器基數位光子相關器** - 基於 Fig. 7.6 的詳細電路
3. **數位相關器概要** - 基於 Fig. 7.4 的電路結構
4. **實驗設置和電子相關器** - 基於 Fig. 7.8 的實驗配置
5. **相關器概要** - 基於 Fig. 7.5 的電路細節
6. **軟體架構對應** - 程式碼模組與硬體電路的對應關係
7. **數據流圖** - 信號和數據的流向
8. **時序圖** - 系統操作的時序關係

這些視覺化圖表可以幫助理解電路的工作原理和軟體實現的對應關係。
