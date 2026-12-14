/*************************************************************************
**  ESP32 J1850VPW Interface (GM Class 2 Serial)
**
**  Former Project J1850-VPW-Arduino-Transceiver-Library
**  https://github.com/matafonoff/J1850-VPW-Arduino-Transceiver-Library
**  by Stepan Matafonov -> matafonoff -> xelb.ru
**
**  Thank you Stephan for your brilliant work sir
**
**  Released under Microsoft Public License
**
**************************************************************************/

#include "pins.h"

bool Pin::isEmpty() const
{
    return !this->_set;
}

void Pin::write(uint8_t val)
{
	digitalWrite(this->_pin, val);  
}

uint8_t Pin::read()
{
	return digitalRead(this->_pin);
}

Pin ::~Pin()
{
    //detachInterrupt(this->_pin);
}

Pin::Pin()
{
    this->_mode = PIN_MODE_INPUT;
    this->_set = false;
    this->_pin = 0xFF;
}

// An output starts at initialLevel without first passing through the other
// level: a TX pin must come up passive, or it pulses the bus.
Pin::Pin(uint8_t pin, PIN_MODES mode, uint8_t initialLevel)
{
    // Configure the pin based on the specified mode
	if (mode == PIN_MODE_INPUT) {
		pinMode(pin, INPUT);
	} else if (mode == PIN_MODE_INPUT_PULLUP) {
		pinMode(pin, INPUT_PULLUP);
	} else if (mode == PIN_MODE_OUTPUT) {
#if defined(ARDUINO_ARCH_RENESAS)
		// The core's pinMode(OUTPUT) also writes the output register LOW,
		// so set direction and level in one register write instead.
		R_IOPORT_PinCfg(NULL, g_pin_cfg[pin].pin,
		                IOPORT_CFG_PORT_DIRECTION_OUTPUT |
		                (initialLevel == LOW ? IOPORT_CFG_PORT_OUTPUT_LOW
		                                     : IOPORT_CFG_PORT_OUTPUT_HIGH));
#else
		digitalWrite(pin, initialLevel);  // AVR: sets the level (or pull-up) first
		pinMode(pin, OUTPUT);
		digitalWrite(pin, initialLevel);
#endif
	}

    this->_mode = mode;
    this->_set = true;
    this->_pin = pin;
}
