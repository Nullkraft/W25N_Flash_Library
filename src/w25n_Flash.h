#pragma once

#include <stdint.h>

#include "w25n_command_codes.h"
#include "w25n_transport.h"

class W25N_Flash {
public:
    explicit W25N_Flash(SPIClass& spi = SPI);

    void begin();
    void readJedecId(uint8_t& manufacturerId, uint16_t& deviceId);
    void readStatus(uint8_t registerAddress, uint8_t* value);
    void pageDataRead(uint16_t pageAddress);
    bool isBusy();

private:
    W25nTransport _transport;
};
