#include "tcp_master.h"
#include <WiFi.h>
#include <ModbusIP_ESP8266.h>

static ModbusIP mb;

void tcp_master_init(const char* ssid, const char* password) {
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWiFi Connected! IP ESP32: " + WiFi.localIP().toString());
    mb.client();
}

void tcp_master_update() {
    mb.task();
}

void tcp_master_read_regs(IPAddress serverIp, uint16_t startAddr, uint16_t* buffer, uint16_t count) {
    if (!mb.isConnected(serverIp)) {
        mb.connect(serverIp);
        return;
    }
    mb.readHreg(serverIp, startAddr, buffer, count);
}