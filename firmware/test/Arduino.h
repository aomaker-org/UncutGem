#ifndef MOCK_ARDUINO_H
#define MOCK_ARDUINO_H

#include <stdint.h>
#include <queue>
#include <string.h>

typedef uint8_t byte;

#define OUTPUT 1
#define HIGH 1
#define LOW 0
#define VSPI 3
#define MSBFIRST 1
#define SPI_MODE0 0

void pinMode(byte pin, int mode);
void digitalWrite(byte pin, int val);
void delay(int ms);
extern std::queue<int> mock_adc_values;
int analogReadMilliVolts(byte pin);

class MockSerialClass {
public:
    void println(int v) {}
};
extern MockSerialClass Serial;

#define MISO 19
#define MOSI 23
#define SCK 18
#define SS 5

#define lowByte(w) ((uint8_t) ((w) & 0xff))

class SPISettings {
public:
    SPISettings(int clock, int bitOrder, int dataMode) {}
};

class SPIClass {
public:
    SPIClass(int spi_bus) {}
    void begin(int sck, int miso, int mosi, int ss) {}
    void beginTransaction(SPISettings settings) {}
    void transfer(byte data) {}
    void endTransaction() {}
};

#endif
