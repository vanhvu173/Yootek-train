#include "rtu_slave.h"

void RtuSlave::begin() {
    _cfg.port->begin(_cfg.baud, SERIAL_8N1, _cfg.rxPin, _cfg.txPin);
    _mb.begin(_cfg.port, _cfg.dePin);
    _mb.slave(_cfg.slaveId);
    _mb.addCoil(0, false, _bank.size());   // coil 0..7 <-> relay 1..8 (FC01/FC05/FC15)
}

void RtuSlave::update() {
    _mb.task();
    for (uint8_t i = 0; i < _bank.size(); i++) {
        _bank.set(i, _mb.Coil(i));
    }
}
