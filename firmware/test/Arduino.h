#ifndef MOCK_ARDUINO_H
#define MOCK_ARDUINO_H

#include <stdint.h>
#include <string.h>

typedef uint8_t byte;

#define HIGH 1
#define LOW 0
#define OUTPUT 1
#define INPUT 0
#define MSBFIRST 1
#define SPI_MODE0 0

#define SCK 18
#define MISO 19
#define MOSI 23
#define SS 5
#define FSPI 1
#define CONFIG_IDF_TARGET_ESP32 1
#define VSPI 3

extern void pinMode(uint8_t pin, uint8_t mode);
extern void digitalWrite(uint8_t pin, uint8_t val);
extern int analogReadMilliVolts(uint8_t pin);
extern void delay(uint32_t ms);

#define lowByte(w) ((uint8_t) ((w) & 0xff))

class Serial_ {
public:
    void println(int);
};
extern Serial_ Serial;

struct SPISettings {
    SPISettings(uint32_t clock, uint8_t bitOrder, uint8_t dataMode) {}
};

class SPIClass {
public:
    SPIClass(uint8_t spi_bus) {}
    void begin(int8_t sck=-1, int8_t miso=-1, int8_t mosi=-1, int8_t ss=-1) {}
    void beginTransaction(SPISettings settings) {}
    void transfer(uint8_t data) {}
    void endTransaction() {}
};

#endif
