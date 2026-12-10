#include "relay_bank.h"

// ---------- Relay ----------
Relay::Relay(uint8_t pin, bool activeLow)
    : _pin(pin), _activeLow(activeLow), _on(false) {}

uint8_t Relay::level(bool on) const {
    return (on ^ _activeLow) ? HIGH : LOW;
}

void Relay::begin() {
    digitalWrite(_pin, level(false));   // chốt mức tắt trước, relay không nháy lúc khởi động
    pinMode(_pin, OUTPUT);
    digitalWrite(_pin, level(false));
    _on = false;
}

bool Relay::set(bool on) {
    if (on == _on) return false;
    _on = on;
    digitalWrite(_pin, level(on));
    return true;
}

// ---------- RelayBank ----------
RelayBank::RelayBank(const uint8_t* pins, uint8_t count, bool activeLow)
    : _count(count > MAX_RELAYS ? MAX_RELAYS : count), _log(true) {
    for (uint8_t i = 0; i < _count; i++) {
        _relays[i] = Relay(pins[i], activeLow);
    }
}

void RelayBank::begin() {
    for (uint8_t i = 0; i < _count; i++) _relays[i].begin();
}

void RelayBank::set(uint8_t index, bool on) {
    if (index >= _count) return;
    if (_relays[index].set(on) && _log) {
        Serial.printf("[RELAY] %u (GPIO %u) -> %s\n",
                      index + 1, _relays[index].pin(), on ? "ON" : "OFF");
    }
}

bool RelayBank::get(uint8_t index) const {
    return index < _count ? _relays[index].isOn() : false;
}
