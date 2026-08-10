#ifndef ARDUINO_H
#define ARDUINO_H

#include <stdint.h>
#include <iostream>
#include <cstring>
#include "SPI.h"

typedef uint8_t byte;

#define OUTPUT 1
#define HIGH 1
#define LOW 0
#define FSPI 1
#define MSBFIRST 1
#define SPI_MODE0 0

void pinMode(uint8_t pin, uint8_t mode);
void digitalWrite(uint8_t pin, uint8_t val);
int analogReadMilliVolts(uint8_t pin);
void delay(uint32_t ms);
void delayMicroseconds(uint32_t us);
uint8_t lowByte(uint32_t w);

class SerialClass {
public:
    void println(int val);
};

extern SerialClass Serial;

#endif

#ifndef SCK
#define SCK 18
#define MISO 19
#define MOSI 23
#define SS 5
#endif
void yield();
