// TCA9548A.h
#ifndef TCA9548A_H
#define TCA9548A_H

#include <Arduino.h>
#include <Wire.h>

class TCA9548A {
    public:

        // OBJECT CONSTRUCTION
        TCA9548A(
            uint8_t address = 0x70, 
            TwoWire &wire = Wire
        )
            : 
            _address(address), 
            _wire(&wire), 
            _activeChannel(0xFF) 
        {}

        // PUBLIC API
        void selectChannel(uint8_t channel) {
            if (channel > 7 || channel == _activeChannel) return; // skip redundant writes
            _wire->beginTransmission(_address);
            _wire->write(1 << channel);
            _wire->endTransmission();
            _activeChannel = channel;
        }

        void disableAll() {
            _wire->beginTransmission(_address);
            _wire->write(0x00);
            _wire->endTransmission();
            _activeChannel = 0xFF;
        }

    private:
        
        // PRIVATE ATTRIBUTES
        uint8_t _address;
        TwoWire *_wire;
        uint8_t _activeChannel; // cache to avoid redundant selects
};

#endif