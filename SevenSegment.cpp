#include "../include/SevenSegment.h"
#include <iostream>

using namespace std;

// Define segment patterns for digits 0-9
// From DE1-SoC document — address 0xFF200020
// Each value tells which segments to light up
const int SevenSegment::segTable[10] = {
    0x3F,  // 0 → 0111111
    0x06,  // 1 → 0000110
    0x5B,  // 2 → 1011011
    0x4F,  // 3 → 1001111
    0x66,  // 4 → 1100110
    0x6D,  // 5 → 1101101
    0x7D,  // 6 → 1111101
    0x07,  // 7 → 0000111
    0x7F,  // 8 → 1111111
    0x6F   // 9 → 1101111
};

// Constructor
// Calls parent constructor with name and type
SevenSegment::SevenSegment() : Peripheral("SevenSegment", "OUTPUT") {
    currentDigit  = 0;
    displayNumber = 0;
    cout << "[SEG] SevenSegment display initialized" << endl;
}

// control() — POLYMORPHISM function
// Called when DeviceController sends a command
void SevenSegment::control(string command) {
    if (command == "CLEAR") {
        clearDisplay();
    }
    else {
        // convert string to integer
        int digit = stoi(command);

        // validate digit is 0-9
        if (digit >= 0 && digit <= 9) {
            showDigit(digit);
        }
        else {
            cout << "[SEG] Error: digit must be 0-9" << endl;
        }
    }
}

// Show a digit on 7-segment display
void SevenSegment::showDigit(int digit) {
    currentDigit = digit;

    // get segment pattern from table
    int pattern = segTable[digit];

    cout << "[SEG] Showing digit: " << digit << endl;
    cout << "[SEG] Segment pattern: 0x" << hex << pattern << dec << endl;
    cout << "[SEG] Sending to address: 0xFF200020 (HEX0-HEX3)" << endl;
    cout << "[SEG] Command sent: SEG:" << digit << endl;
}

// Clear all displays
void SevenSegment::clearDisplay() {
    currentDigit = 0;
    cout << "[SEG] Clearing display" << endl;
    cout << "[SEG] Sending pattern: 0x00 to 0xFF200020" << endl;
    cout << "[SEG] Sending pattern: 0x00 to 0xFF200030" << endl;
}

// Getter
int SevenSegment::getCurrentDigit() {
    return currentDigit;
}

// Destructor
SevenSegment::~SevenSegment() {
    cout << "SevenSegment object destroyed" << endl;
}