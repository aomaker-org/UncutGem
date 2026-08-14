#pragma once

#include <stdint.h>

struct SPISettings {
    SPISettings(uint32_t clock, uint8_t bitOrder, uint8_t dataMode) {}
};

class SPIClass {
public:
    SPIClass() {}
    SPIClass(uint8_t spi_bus) {}
    void begin(uint8_t sck, uint8_t miso, uint8_t mosi, uint8_t ss) {}
    void beginTransaction(SPISettings settings) {}
    void endTransaction() {}
    void transfer(uint8_t data) {}
};

extern SPIClass SPI;
