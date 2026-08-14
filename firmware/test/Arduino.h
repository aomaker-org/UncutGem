#pragma once

#include <stdint.h>
#include "SPI.h"

#define LOW 0
#define HIGH 1
#define OUTPUT 1
#define INPUT 0

typedef uint8_t byte;

// Mock functions
extern int analogReadMilliVolts(uint8_t pin);
extern void digitalWrite(uint8_t pin, uint8_t val);

// Missing definitions from ESP32 Arduino
#define MISO 19
#define MOSI 23
#define SCK 18
#define SS 5
#define MSBFIRST 1
#define SPI_MODE0 0

#include <string.h>

void delay(uint32_t ms);
void pinMode(uint8_t pin, uint8_t mode);
uint8_t lowByte(uint32_t val);

#ifndef VSPI
#define VSPI 3
#endif
#ifndef FSPI
#define FSPI 1
#endif

class SerialMock {
public:
    void println(int val) {}
};

extern SerialMock Serial;
