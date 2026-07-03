#ifndef LED_H
#define LED_H

#include "Peripheral.h"
#include <string>

// LED class — inherits from Peripheral
// This is INHERITANCE
class LED : public Peripheral {

private:
    int ledPattern;       // stores current LED pattern e.g. 0x3FF
    bool isOn;            // tracks if LED is on or off

public:
    // Constructor
    LED();

    // Override control() from Peripheral
    // This is POLYMORPHISM
    virtual void control(std::string command) override;

    // LED specific functions
    void turnOn();
    void turnOff();
    void setPattern(int pattern);

    // Getter
    bool getStatus();

    // Destructor
    virtual ~LED();
};

#endif