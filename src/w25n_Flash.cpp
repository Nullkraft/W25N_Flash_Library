#include "w25n_Flash.h"

W25N_Flash::W25N_Flash(SPIClass& spi)
    : _transport(spi)
{
}

void W25N_Flash::begin()
{
    _transport.begin();
}

void W25N_Flash::readJedecId(uint8_t& manufacturerId, uint16_t& deviceId)
{
    const uint8_t command[] = {
        static_cast<uint8_t>(CmdJededId >> 8),
        static_cast<uint8_t>(CmdJededId),
    };
    uint8_t id[3];
    _transport.transfer(command, sizeof(command), nullptr, 0U, id, sizeof(id));
    manufacturerId = id[0];
    deviceId = (static_cast<uint16_t>(id[1]) << 8) | id[2];
}

void W25N_Flash::readStatus(uint8_t registerAddress, uint8_t* value)
{
    const uint8_t command[] = {CmdReadRegisters, registerAddress};

    _transport.transfer(command, sizeof(command), nullptr, 0U, value, 1U);
}

void W25N_Flash::pageDataRead(uint16_t pageAddress)
{
    // 13h + 8 dummy clocks + 16-bit page address; CS must rise after this transfer.
    const uint8_t command[] = {
        CmdPageDataRead,
        0x00U,
        static_cast<uint8_t>(pageAddress >> 8),
        static_cast<uint8_t>(pageAddress),
    };
    _transport.transfer(command, sizeof(command), nullptr, 0U, nullptr, 0U);
}

bool W25N_Flash::isBusy()
{
    uint8_t status = 0U;
    readStatus(RegAddrStatus, &status);
    return (status & StatusBusyMask) != 0U;
}
