# RISC-V Photon Correlator Simulation Project

## 專案概述
本專案使用 RISC-V 處理器架構來模擬光子相關器電路設計，主要基於以下電路圖：
- Fig. 7.6: 微處理器基數位光子相關器
- Fig. 7.4: 數位相關器概要
- Fig. 7.8: 實驗設置和電子相關器方塊圖
- Fig. 7.5: 相關器概要

## 專案結構
```
photon_correlator_riscv/
├── README.md
├── Makefile
├── src/
│   ├── main.c
│   ├── correlator_core.c
│   ├── correlator_core.h
│   ├── shift_register.c
│   ├── shift_register.h
│   ├── counters.c
│   ├── counters.h
│   ├── control_logic.c
│   └── control_logic.h
├── test/
│   ├── test_correlator.c
│   └── test_vectors.h
├── include/
│   └── riscv_headers.h
└── build/
    └── (編譯輸出檔案)
```

## 功能特色
- 光子檢測事件處理
- 移位暫存器延遲線
- BCD 計數器和二進位計數器
- 相關計算邏輯
- 時序控制系統
- 多通道分析器介面

## 編譯和執行
```bash
make clean
make all
make test
```

## 硬體需求
- RISC-V 處理器（模擬器或實際硬體）
- 最小 32KB RAM
- 時鐘頻率：1MHz - 100MHz

## 參考文獻
- S. Chopra, *Statistical and Quantum Optics*
