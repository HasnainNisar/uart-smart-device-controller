#include "../include/LED.h"
#include <iostream>

using namespace std;

// Constructor
// Calls parent constructor with name and type
LED::LED() : Peripheral("LED", "OUTPUT") {
    ledPattern = 0x000;   // all LEDs off at start
    isOn = false;
}

// control() — this is the POLYMORPHISM function
// Called when DeviceController sends a command
void LED::control(string command) {
    if (command == "ON") {
        turnOn();
    }
    else if (command == "OFF") {
        turnOff();
    }
    else {
        // treat as pattern e.g. "101" = binary pattern
        int pattern = stoi(command, nullptr, 2);  // convert binary string to int
        setPattern(pattern);
    }
}

// Turn all LEDs on
void LED::turnOn() {
    ledPattern = 0x3FF;   // 0x3FF = 1111111111 = all 10 LEDs on
    isOn = true;
    cout << "[LED] Sending command: LED:ON" << endl;
    cout << "[LED] Pattern: 0x3FF — all 10 LEDs ON" << endl;
}

// Turn all LEDs off
void LED::turnOff() {
    ledPattern = 0x000;   // 0x000 = 0000000000 = all LEDs off
    isOn = false;
    cout << "[LED] Sending command: LED:OFF" << endl;
    cout << "[LED] Pattern: 0x000 — all 10 LEDs OFF" << endl;
}

// Set specific pattern
void LED::setPattern(int pattern) {
    ledPattern = pattern;
    isOn = (pattern != 0);
    cout << "[LED] Sending command: LED:" << pattern << endl;
    cout << "[LED] Pattern: " << pattern << endl;
}

// Getter
bool LED::getStatus() {
    return isOn;
}

// Destructor
LED::~LED() {
    cout << "LED object destroyed" << endl;
}