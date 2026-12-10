#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#include <Arduino.h>

#define RELAY_COUNT       8
#define RELAY_ACTIVE_LOW  true   // true: relay đóng khi chân ở mức LOW. Đổi theo kết quả dò chân

// GPIO của relay 1..8: PHẢI sửa theo sơ đồ chân thật của board ESP32 relay x8
static const uint8_t RELAY_PINS[RELAY_COUNT] = {13, 12, 14, 27, 26, 25, 33, 32};

struct RtuConfig {
    HardwareSerial* port;   // &Serial (UART0, dùng chung cổng USB-UART) hoặc &Serial2
    long    baud;
    int8_t  rxPin;          // -1 = chân mặc định của UART
    int8_t  txPin;
    int8_t  dePin;          // -1 nếu không dùng chân DE/RE
    uint8_t slaveId;
};

// RTU trên UART0: TX/RX của USB-to-UART nối vào RXD0/TXD0 của board.
// Muốn dùng UART2 + RS485: {&Serial2, 9600, 16, 17, -1, 1}
static const RtuConfig RTU_CFG = {&Serial, 9600, -1, -1, -1, 1};

#endif
