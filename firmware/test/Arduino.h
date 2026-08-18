#pragma once
#include <stdint.h>
#include <stdio.h>
#include <queue>
#include <cstring>
#include <iostream>

#define OUTPUT 1
#define HIGH 1
#define LOW 0
#define FSPI 1

extern std::queue<int> mocked_analog_values;
extern int mocked_delay_calls;

inline int analogReadMilliVolts(int pin) {
    if (!mocked_analog_values.empty()) {
        int val = mocked_analog_values.front();
        mocked_analog_values.pop();
        return val;
    }
    return 0; // Default return if queue is empty
}

inline void delay(unsigned long ms) {
    mocked_delay_calls++;
}

inline void pinMode(int pin, int mode) {}
inline void digitalWrite(int pin, int val) {}
inline uint8_t lowByte(uint32_t w) { return (uint8_t)(w & 0xff); }

class SerialMock {
public:
    void println(int val) {}
    void print(const char* val) {}
};
extern SerialMock Serial;

class SPIClass {
public:
    SPIClass() {}
    SPIClass(int id) {}
    void begin(int sck, int miso, int mosi, int ss) {}
    void beginTransaction(int settings) {}
    void transfer(uint8_t data) {}
    void endTransaction() {}
};

#define MSBFIRST 1
#define SPI_MODE0 0
inline int SPISettings(int clock, int bitOrder, int dataMode) { return 0; }

typedef uint8_t byte;

// Used in ADF4350.h
#define MISO 19
#define MOSI 23
#define SCK 18
#define SS 5

extern SPIClass* spi;
