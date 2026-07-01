// AS5600.h
#ifndef AS5600_H
#define AS5600_H

#include <Arduino.h>
#include <Wire.h>
#include "TCA9548A.h"

class AS5600 {
    public:

        // OBJECT CONSTRUCTION
        AS5600(
            uint8_t I2C_ADDRESS = 0x36, 
            TwoWire &wire = Wire, 
            TCA9548A *mux = nullptr, 
            uint8_t muxChannel = 0
        )
            : 
            _address(I2C_ADDRESS), 
            _wire(&wire), 
            _mux(mux), 
            _muxChannel(muxChannel) 
        {}

        // PUBLIC API
        uint16_t readAngleReg() { return readRegister16(0x0E); }
        float getAngleDegrees() { return readAngleReg() * 360.0f / 4096.0f; }
        float getAngleRadians() { return readAngleReg() * TWO_PI / 4096.0f; }

    private:

        // PRIVATE ATTRIBUTES
        uint8_t _address;
        TwoWire *_wire;
        TCA9548A *_mux;
        uint8_t _muxChannel;

        // PRIVATE METHODS
        void selectMux() { if (_mux) _mux->selectChannel(_muxChannel); }

        uint16_t readRegister16(uint8_t reg) {
            selectMux();
            _wire->beginTransmission(_address);
            _wire->write(reg);
            _wire->endTransmission(false);
            _wire->requestFrom(_address, (uint8_t)2);
            uint16_t hi = _wire->read();
            uint16_t lo = _wire->read();
            return (hi << 8) | lo;
        }
};

#endif