#ifndef RTU_MASTER_H
#define RTU_MASTER_H

#include <Arduino.h>

void rtu_master_init(long baud, int rxPin, int txPin);
void rtu_master_update();
bool rtu_master_read_regs(uint8_t slaveId, uint16_t startAddr, uint16_t* buffer, uint16_t count);

#endif