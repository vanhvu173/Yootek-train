#ifndef RELAY_BANK_H
#define RELAY_BANK_H

#include <Arduino.h>

class Relay {
public:
    Relay(uint8_t pin = 255, bool activeLow = true);
    void begin();                 // chốt mức tắt rồi mới bật OUTPUT
    bool set(bool on);            // trả về true nếu trạng thái thật sự đổi
    bool isOn() const { return _on; }
    uint8_t pin() const { return _pin; }

private:
    uint8_t _pin;
    bool _activeLow;
    bool _on;
    uint8_t level(bool on) const;
};

class RelayBank {
public:
    static const uint8_t MAX_RELAYS = 8;

    RelayBank(const uint8_t* pins, uint8_t count, bool activeLow);
    void begin();
    void set(uint8_t index, bool on);   // index 0..count-1
    bool get(uint8_t index) const;
    uint8_t size() const { return _count; }
    void setLog(bool enabled) { _log = enabled; }

private:
    Relay _relays[MAX_RELAYS];
    uint8_t _count;
    bool _log;
};

#endif
