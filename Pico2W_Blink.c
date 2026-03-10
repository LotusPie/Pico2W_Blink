#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"

// 定義 DHT22 連接的腳位：對應圖上的 GP15
#define DATA_PIN 15 

// 宣告一個全域變數陣列來存 40 bits (5 bytes) 的資料
int data[5];

void read_dht22() {
    uint last_state = 1;
    uint counter = 0;
    uint j = 0, i;
    
    // 每次讀取前先把陣列清空
    for (int k = 0; k < 5; k++) data[k] = 0;

    // --- 1. 喚醒感測器 (Wake up sensor) ---
    gpio_set_dir(DATA_PIN, GPIO_OUT);
    gpio_put(DATA_PIN, 0);
    // DHT22 比較敏感，喚醒時間不能太長，通常 1~2 毫秒即可
    sleep_ms(2); 
    gpio_set_dir(DATA_PIN, GPIO_IN);

    // --- 2. 接收並解析 40 bits 數據 ---
    for (i = 0; i < 85; i++) {
        counter = 0;
        while (gpio_get(DATA_PIN) == last_state) {
            counter++;
            sleep_us(1); 
            if (counter == 255) break; 
        }
        last_state = gpio_get(DATA_PIN);
        if (counter == 255) break;

        if ((i >= 4) && (i % 2 == 0)) {
            data[j / 8] <<= 1;
            if (counter > 40) { 
                data[j / 8] |= 1;
            }
            j++; 
        }
    }

    // --- 3. 檢查校驗碼 (Checksum) 與解析 DHT22 專屬格式 ---
    if ((j >= 40) && (data[4] == ((data[0] + data[1] + data[2] + data[3]) & 0xFF))) {
        
        // 【DHT22 專屬解析邏輯】
        // 濕度：將 data[0] 和 data[1] 合併成 16-bit，再除以 10.0
        float humidity = (float)((data[0] << 8) | data[1]) / 10.0;
        
        // 溫度：將 data[2] 和 data[3] 合併成 16-bit
        // 注意：data[2] 的最高位元如果是 1，代表是零下溫度 (負數)
        int temp_16bit = ((data[2] & 0x7F) << 8) | data[3];
        float temperature = (float)temp_16bit / 10.0;
        if (data[2] & 0x80) { // 處理負溫度
            temperature = -temperature;
        }

        printf("【成功】真實室溫: %.1f 度 C | 室內濕度: %.1f %%\n", temperature, humidity);
    } else {
        printf("【警告】訊號干擾或格式錯誤，讀取失敗，等待下一次採樣...\n");
    }
}

int main() {
    stdio_init_all();
    gpio_init(DATA_PIN);

    sleep_ms(1000);
    printf("系統啟動，開始讀取高精度 DHT22...\n");

    while (true) {
        read_dht22();
        // DHT22 建議採樣間隔至少 2 秒
        sleep_ms(2000); 
    }
}