#ifndef SPI_H
#define SPI_H

#include <stdint.h>

class SPISettings {
public:
    SPISettings(uint32_t clock, uint8_t bitOrder, uint8_t dataMode) {}
};

class SPIClass {
public:
    SPIClass(uint8_t spi_bus) {}
    void begin(int8_t sck, int8_t miso, int8_t mosi, int8_t ss) {}
    void beginTransaction(SPISettings settings) {}
    void transfer(uint8_t data) {}
    void endTransaction() {}
};

#endif
