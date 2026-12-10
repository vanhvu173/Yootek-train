#include <Arduino.h>
#include "app_config.h"
#include "relay_bank.h"
#include "rtu_slave.h"

static RelayBank relays(RELAY_PINS, RELAY_COUNT, RELAY_ACTIVE_LOW);
static RtuSlave  slave(relays, RTU_CFG);

void setup() {
    relays.begin();

    // Nếu Modbus RTU chiếm UART0 (&Serial) thì không được in log ra Serial,
    // log sẽ chen vào khung Modbus và làm hỏng giao tiếp
    bool logOn = (RTU_CFG.port != &Serial);
    relays.setLog(logOn);
    if (logOn) {
        Serial.begin(115200);
        Serial.printf("=== ESP32 RELAY X8 - %s (ID %d, %ld 8N1) ===\n",
                      slave.name(), RTU_CFG.slaveId, RTU_CFG.baud);
    }

    slave.begin();
}

void loop() {
    slave.update();
}
