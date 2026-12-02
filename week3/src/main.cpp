#include <Arduino.h>
#include "rtu_master.h"
#include "tcp_master.h"

// Chọn 0 để test Modbus RTU (qua UART2) | Chọn 1 để test Modbus TCP (qua Wi-Fi)
#define USE_MODBUS_TCP  0

const char* WIFI_SSID = "Ten_WiFi_Nha_Ban";
const char* WIFI_PASS = "Mat_Khau_WiFi";
IPAddress pcSlaveIp(192, 168, 1, 15); // IP của Laptop chạy phần mềm Modbus Slave

uint16_t holdingRegs[3] = {0};
unsigned long lastPoll = 0;

void setup() {
    Serial.begin(115200);

#if USE_MODBUS_TCP == 0
    rtu_master_init(9600, 16, 17); // Baud 9600, RX2=16, TX2=17
    Serial.println("=== ESP32 MODBUS RTU MASTER ===");
#else
    tcp_master_init(WIFI_SSID, WIFI_PASS);
    Serial.println("=== ESP32 MODBUS TCP CLIENT ===");
#endif
}

void loop() {
#if USE_MODBUS_TCP == 0
    rtu_master_update();
    if (millis() - lastPoll >= 1000) {
        lastPoll = millis();
        rtu_master_read_regs(1, 0, holdingRegs, 3);
        Serial.printf("[RTU Read] Reg0: %u | Reg1: %u | Reg2: %u\n",
                      holdingRegs[0], holdingRegs[1], holdingRegs[2]);
    }
#else
    tcp_master_update();
    if (millis() - lastPoll >= 1000) {
        lastPoll = millis();
        tcp_master_read_regs(pcSlaveIp, 0, holdingRegs, 3);
        Serial.printf("[TCP Read] Reg0: %u | Reg1: %u | Reg2: %u\n",
                      holdingRegs[0], holdingRegs[1], holdingRegs[2]);
    }
#endif
}