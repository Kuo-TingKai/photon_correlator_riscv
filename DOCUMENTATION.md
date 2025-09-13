# RISC-V Photon Correlator Simulation - 技術文件

## 專案概述

本專案實現了一個基於 RISC-V 架構的光子相關器模擬系統，主要用於模擬光子相關光譜學（Photon Correlation Spectroscopy, PCS）中的數位相關器電路。該系統基於提供的電路圖設計，包括微處理器基數位光子相關器、數位相關器概要、實驗設置和電子相關器方塊圖等。

## 系統架構

### 核心模組

1. **Correlator Core (correlator_core.c/h)**
   - 光子相關器核心邏輯
   - 輸入信號處理（PMT 和 Start 信號）
   - 移位暫存器延遲線
   - BCD 計數器和二進位計數器
   - 相關計算邏輯
   - 8085 微處理器介面

2. **Shift Register (shift_register.c/h)**
   - 移位暫存器模組
   - 延遲線實現
   - 並行載入和序列輸出
   - 左旋轉和右旋轉操作

3. **Counters (counters.c/h)**
   - BCD 計數器
   - 二進位計數器
   - 計數器陣列
   - 進位輸出處理

4. **Control Logic (control_logic.c/h)**
   - 時序控制單元
   - 時鐘產生器
   - 狀態機
   - 控制信號產生

### 電路圖對應

#### Fig. 7.6: 微處理器基數位光子相關器
- **PMT 輸入**: 光電倍增管輸入信號
- **Start 信號**: 開始信號
- **時鐘選擇**: 100 kHz, 10 kHz, 1 kHz, 1 MHz
- **移位暫存器**: 延遲線實現
- **BCD 計數器**: 6 個 BCD 計數器
- **8085 介面**: 微處理器介面

#### Fig. 7.4: 數位相關器概要
- **1/0 截取盒**: 輸入信號處理
- **移位暫存器**: 延遲線
- **二進位計數器鏈**: 16 個通道
- **多工器**: 15.1 和 16.1 多工器
- **RAM**: 1024 x 1 記憶體
- **顯示器**: 八進位相關顯示

#### Fig. 7.8: 實驗設置和電子相關器
- **光源**: 雷射光源
- **檢測系統**: 兩個檢測器
- **相關器**: 數位相關器電路
- **時序控制**: 時鐘產生和延遲

#### Fig. 7.5: 相關器概要
- **時序時鐘**: 1 µsec 脈衝
- **輸入處理**: Input 1 和 Input 2
- **BCD 計數器**: 6 個 BCD 計數器
- **讀取控制**: 讀取時鐘和閘門

## 技術規格

### 硬體需求
- **處理器**: RISC-V 架構
- **記憶體**: 最小 32KB RAM
- **時鐘頻率**: 1MHz - 100MHz
- **I/O 介面**: UART, GPIO, 記憶體映射 I/O

### 軟體規格
- **程式語言**: C99
- **編譯器**: riscv64-unknown-elf-gcc
- **標準函式庫**: 標準 C 函式庫
- **數學函式庫**: libm

### 功能特色
- 光子檢測事件處理
- 移位暫存器延遲線（最大 128 位）
- BCD 計數器（4 位數）
- 二進位計數器（32 位）
- 相關計算邏輯
- 時序控制系統
- 多通道分析器介面
- 8085 微處理器相容介面

## 使用說明

### 編譯和建置

```bash
# 清理建置檔案
make clean

# 建置主程式
make all

# 建置並執行測試
make test

# 建置並執行模擬
make sim

# 建置並執行互動模式
make run

# 建置除錯版本
make debug

# 建置發行版本
make release
```

### 執行模式

#### 1. 互動模式
```bash
./build/photon_correlator
```

可用命令：
- `help` - 顯示幫助
- `status` - 顯示狀態
- `reset` - 重置系統
- `clock <freq>` - 設定時鐘頻率
- `pmt <value>` - 設定 PMT 輸入
- `start <value>` - 設定開始信號
- `stop <value>` - 設定停止信號
- `update` - 更新控制單元
- `data` - 顯示相關數據

#### 2. 模擬模式
```bash
./build/photon_correlator --sim
```

#### 3. 測試模式
```bash
./build/photon_correlator --test
```

### API 使用範例

```c
#include "correlator_core.h"
#include "control_logic.h"

// 初始化相關器
correlator_core_t correlator;
correlator_init(&correlator);

// 設定時鐘頻率
correlator_set_clock_freq(&correlator, CLOCK_1MHZ);

// 處理輸入信號
correlator_process_input(&correlator, 1, 1); // PMT=1, Start=1

// 讀取相關數據
uint32_t data;
correlator_read_data(&correlator, &data, 0); // 讀取通道 0

// 初始化控制單元
control_unit_t control;
control_unit_init(&control);

// 設定控制信號
control_unit_set_start(&control, 1);
control_unit_set_enable(&control, 1);

// 更新控制單元
control_unit_update(&control);
```

## 測試和驗證

### 單元測試
- 相關器核心測試
- 移位暫存器測試
- 計數器測試
- 控制邏輯測試
- 整合測試

### 測試向量
- PMT 輸入測試向量
- 時鐘頻率測試向量
- 移位暫存器測試數據
- BCD 計數器測試值
- 相關模式測試

### 性能測試
- 1000 個週期測試
- 16 個通道測試
- 1 MHz 時鐘頻率測試

## 電路模擬

### 時序圖
```
時鐘:     |--|  |--|  |--|  |--|
PMT:      |----|      |--|      |
Start:    |----|                  |
延遲:         |----|              |
讀取:              |--|  |--|  |--|
```

### 狀態轉換圖
```
IDLE -> START -> RUNNING -> DELAY -> READ -> RUNNING
  ^                                    |
  |                                    v
  <-------- STOP <-------------------|
```

## 故障排除

### 常見問題

1. **編譯錯誤**
   - 確保已安裝 RISC-V 工具鏈
   - 檢查 Makefile 中的編譯器路徑

2. **執行錯誤**
   - 檢查輸入參數是否有效
   - 確認系統已正確初始化

3. **測試失敗**
   - 檢查測試向量是否正確
   - 確認硬體模擬環境

### 除錯技巧

1. **啟用除錯模式**
   ```bash
   make debug
   ```

2. **使用 GDB 除錯**
   ```bash
   riscv64-unknown-elf-gdb build/photon_correlator
   ```

3. **檢查狀態**
   ```c
   printf("State: %u\n", control_unit_get_state(&control));
   printf("Error: %d\n", correlator_get_status(&correlator));
   ```

## 擴展和自定義

### 添加新功能
1. 在相應的 .h 檔案中定義函數原型
2. 在 .c 檔案中實現函數
3. 更新測試檔案
4. 更新文件

### 修改硬體參數
1. 編輯 `include/riscv_headers.h`
2. 修改相關常數定義
3. 重新編譯和測試

### 添加新的測試
1. 在 `test/test_correlator.c` 中添加測試函數
2. 在 `test/test_vectors.h` 中添加測試向量
3. 更新主測試函數

## 參考文獻

1. H. Bohidar, S. Kularni, S.Prasad, S. Chopra J. (1980) - Statistical and Quantum Optics
2. S. Chopra and L. Mandel (1973) - Photon Correlation Spectroscopy
3. S. Chopra and L. Mandel (1972) - Digital Correlator Design

## 授權

本專案採用 MIT 授權條款。

## 貢獻

歡迎提交問題報告和功能請求。請確保：
1. 遵循現有的程式碼風格
2. 添加適當的測試
3. 更新相關文件

## 聯絡資訊

如有問題或建議，請聯繫專案維護者。
