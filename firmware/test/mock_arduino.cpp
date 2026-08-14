#include "Arduino.h"
#include <queue>

// Mock implementation variables
std::queue<int> mock_analog_read_values;
int default_analog_read_value = 0;

int analogReadMilliVolts(uint8_t pin) {
    if (!mock_analog_read_values.empty()) {
        int val = mock_analog_read_values.front();
        mock_analog_read_values.pop();
        return val;
    }
    return default_analog_read_value;
}

void digitalWrite(uint8_t pin, uint8_t val) {}

void delay(uint32_t ms) {}
void pinMode(uint8_t pin, uint8_t mode) {}
uint8_t lowByte(uint32_t val) { return val & 0xFF; }

SerialMock Serial;
SPIClass SPI;
