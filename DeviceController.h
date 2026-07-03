#ifndef DEVICECONTROLLER_H
#define DEVICECONTROLLER_H

#include "UARTPort.h"
#include "LED.h"
#include "SevenSegment.h"
#include <string>

// DeviceController — brain of entire program
// Demonstrates COMPOSITION
// It CONTAINS UARTPort, LED, SevenSegment objects inside it

class DeviceController {

private:
    // COMPOSITION — these objects live inside DeviceController
    UARTPort uart;        // has-a UARTPort
    LED led;              // has-a LED
    SevenSegment seg;     // has-a SevenSegment

    bool isRunning;       // controls main loop

public:
    // Constructor — takes port name and baud rate
    DeviceController(std::string portName, int baudRate);

    // Main loop — runs the program
    void run();

    // Process a single command
    void processCommand(std::string command);

    // Show menu to user
    void showMenu();

    // Destructor
    ~DeviceController();
};

#endif