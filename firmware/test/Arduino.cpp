#include "Arduino.h"

MockSerialClass Serial;
std::queue<int> mock_adc_values;

void pinMode(byte pin, int mode) {}
void digitalWrite(byte pin, int val) {}
void delay(int ms) {}

int analogReadMilliVolts(byte pin) {
    if (mock_adc_values.empty()) return 0;
    int val = mock_adc_values.front();
    mock_adc_values.pop();
    return val;
}
