#include "Arduino.h"

std::queue<int> mocked_analog_values;
int mocked_delay_calls = 0;
SPIClass dummySpi;
SPIClass* spi = &dummySpi;
SerialMock Serial;

byte sweepArr[128][6][5];
