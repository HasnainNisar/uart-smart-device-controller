#ifndef SEVENSEGMENT_H
#define SEVENSEGMENT_H

#include "Peripheral.h"
#include <string>

// SevenSegment class — inherits from Peripheral
// This is INHERITANCE
class SevenSegment : public Peripheral {

private:
    int currentDigit;        // stores current digit shown e.g. 5
    int displayNumber;       // which display to use HEX0-HEX5

    // Segment patterns for digits 0-9
    // From DE1-SoC document address 0xFF200020
    static const int segTable[10];

public:
    // Constructor
    SevenSegment();

    // Override control() from Peripheral
    // This is POLYMORPHISM
    virtual void control(std::string command) override;

    // SevenSegment specific functions
    void showDigit(int digit);
    void clearDisplay();

    // Getter
    int getCurrentDigit();

    // Destructor
    virtual ~SevenSegment();
};

#endif