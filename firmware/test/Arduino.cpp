#include "Arduino.h"

void pinMode(uint8_t pin, uint8_t mode) {}
void digitalWrite(uint8_t pin, uint8_t val) {}

extern uint32_t mock_delay_count;
void delay(uint32_t ms) {
    if (ms == 1) mock_delay_count++;
}

int (*mock_analogReadMilliVolts)(uint8_t pin) = nullptr;

int analogReadMilliVolts(uint8_t pin) {
    if (mock_analogReadMilliVolts) {
        return mock_analogReadMilliVolts(pin);
    }
    return 0;
}

Serial_ Serial;
void Serial_::println(int) {}
