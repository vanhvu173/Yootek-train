#include "rtu_master.h"
#include <ModbusRTU.h>

static ModbusRTU mb;

void rtu_master_init(long baud, int rxPin, int txPin) {
    Serial2.begin(baud, SERIAL_8N1, rxPin, txPin);
    mb.begin(&Serial2);
    mb.master();
}

void rtu_master_update() {
    mb.task();
}

bool rtu_master_read_regs(uint8_t slaveId, uint16_t startAddr, uint16_t* buffer, uint16_t count) {
    if (mb.slave()) return false;
    return mb.readHreg(slaveId, startAddr, buffer, count);
}