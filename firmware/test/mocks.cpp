#include "Arduino.h"
#include <vector>

SerialClass Serial;

void pinMode(uint8_t pin, uint8_t mode) {}
void digitalWrite(uint8_t pin, uint8_t val) {}
void delay(uint32_t ms) {}
void delayMicroseconds(uint32_t us) {}
uint8_t lowByte(uint32_t w) {
    return w & 0xff;
}

void SerialClass::println(int val) {}

static std::vector<int> mock_adc_values;
static size_t mock_adc_index = 0;
// Using a mock analogReadMilliVolts
void set_mock_adc_values(const std::vector<int>& values) {
    mock_adc_values = values;
    mock_adc_index = 0;
}

int analogReadMilliVolts(uint8_t pin) {
    if (mock_adc_index < mock_adc_values.size()) {
        return mock_adc_values[mock_adc_index++];
    }
    // Return a default valid value if we run out of mock values to avoid infinite loop by default
    return 0;
}

int yield_call_count = 0;
void yield() {
    yield_call_count++;
}
