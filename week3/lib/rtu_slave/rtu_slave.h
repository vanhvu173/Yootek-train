#ifndef RTU_SLAVE_H
#define RTU_SLAVE_H

#include <ModbusRTU.h>
#include "app_config.h"
#include "modbus_slave.h"

class RtuSlave : public ModbusSlave {
public:
    RtuSlave(RelayBank& bank, const RtuConfig& cfg) : ModbusSlave(bank), _cfg(cfg) {}

    void begin() override;
    void update() override;
    const char* name() const override { return "MODBUS RTU"; }

private:
    RtuConfig _cfg;
    ModbusRTU _mb;
};

#endif
