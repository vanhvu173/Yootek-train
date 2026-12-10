#ifndef MODBUS_SLAVE_H
#define MODBUS_SLAVE_H

#include "relay_bank.h"

// Lớp cơ sở cho một Modbus slave điều khiển RelayBank
class ModbusSlave {
public:
    explicit ModbusSlave(RelayBank& bank) : _bank(bank) {}
    virtual ~ModbusSlave() {}

    virtual void begin() = 0;
    virtual void update() = 0;
    virtual const char* name() const = 0;

protected:
    RelayBank& _bank;
};

#endif
