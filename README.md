# Raspberry Pi Pico 2 W - DHT22 Bare-Metal Driver

這是一個為 Raspberry Pi Pico 2 W 打造的 DHT22 高精度溫濕度感測器 (Temperature and Humidity Sensor) 驅動程式。

本專案最大的特色在於**完全不依賴第三方高階函式庫**。純粹基於 C 語言與官方 Pico SDK，透過控制通用輸入輸出 (General-Purpose Input/Output, GPIO) 腳位，以微秒 (Microsecond) 等級的精準度實作位元響應 (Bit-banging)，從底層解析單線通訊協定 (1-Wire Protocol) 的 40 個位元 (Bits) 原始訊號。

## 🚀 核心技術亮點 (Key Features)
* **底層硬體控制 (Low-level Hardware Control)：** 不使用現成的 Arduino Library，直接操作 GPIO 暫存器狀態。
* **單線通訊協定解析 (1-Wire Protocol Parsing)：** 透過輪詢 (Polling) 與硬體計時器 (Hardware Timer)，精準捕捉微秒級的高低電位轉態。
* **位元運算實戰 (Bitwise Operations)：** 運用位元左移 (`<<`) 與位元或運算 (`|`)，將感測器傳回的 40 次電位波動，即時重組成 5 個位元組 (Bytes) 的物理數據。
* **資料校驗機制 (Checksum Validation)：** 實作同位元檢查邏輯，自動過濾電磁干擾 (Electromagnetic Interference) 造成的錯誤數據。

## 🛠️ 硬體接線指南 (Hardware Wiring)
本專案預設使用含有上拉電阻 (Pull-up Resistor) 的 DHT22 三腳模組版。請在**未通電**狀態下完成以下接線：

| DHT22 模組腳位 | Pico 2 W 實體腳位 (Physical Pin) | 功能說明 |
| :--- | :--- | :--- |
| `VCC` / `+` | **`3V3(OUT)`** (Pin 36) | 提供 3.3V 工作電壓 |
| `GND` / `-` | **`GND`** (例如 Pin 38) | 接地形成迴路 |
| `OUT` / `DATA` | **`GP15`** (Pin 20) | 資料傳輸線 (Data Line) |

## 💻 軟體環境與編譯 (Build Instructions)
本專案採用業界標準的 CMake 建置系統 (Build System)。

1. **開發環境：** Visual Studio Code + Raspberry Pi Pico 官方擴充套件。
2. **編譯設定：** 開發板 (Board) 請務必選擇 `Pico 2 W`。
3. **終端機輸出：** 預設開啟通用序列匯流排 (Universal Serial Bus, USB) 輸出，關閉 UART。編譯完成後，請透過序列埠監控軟體 (Serial Monitor) 查看溫濕度數據。

## 📝 程式碼結構 (Code Structure)
核心解析邏輯位於 `read_dht22()` 函式中：
1. **Wake up sensor:** 主機拉低電位 2 毫秒喚醒感測器。
2. **Bit-banging:** 擷取 80~85 次的電位轉態，並將高電位持續超過 40 微秒的訊號判定為邏輯 `1`。
3. **Data Parsing:** 將 16-bit 的溫濕度資料解碼，並處理最高位元的符號位元 (Sign Bit) 以支援零下溫度測量。

---
*Developed with C Language & Engineering Spirit.*