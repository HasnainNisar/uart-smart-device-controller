#include "../include/DeviceController.h"
#include <iostream>

using namespace std;

// Constructor
DeviceController::DeviceController(string portName, int baudRate)
    : uart(portName, baudRate),   // initialize UARTPort
      led(),                      // initialize LED
      seg()                       // initialize SevenSegment
{
    isRunning = false;
    cout << "==============================" << endl;
    cout << "  UART Smart Device Controller" << endl;
    cout << "==============================" << endl;
}

// Show menu
void DeviceController::showMenu() {
    cout << "\n----- COMMANDS -----"    << endl;
    cout << "LED:ON     → all LEDs on"  << endl;
    cout << "LED:OFF    → all LEDs off" << endl;
    cout << "LED:101    → LED pattern"  << endl;
    cout << "SEG:0-9    → show digit"   << endl;
    cout << "SEG:CLEAR  → clear display"<< endl;
    cout << "EXIT       → quit program" << endl;
    cout << "--------------------"      << endl;
}

// Main loop
void DeviceController::run() {
    // Step 1 — open UART port
    if (!uart.openPort()) {
        cout << "[ERROR] Cannot open UART port. Exiting." << endl;
        return;
    }

    isRunning = true;
    showMenu();

    // Step 2 — keep running until EXIT
    while (isRunning) {
        cout << "\nEnter command: ";
        string command;
        getline(cin, command);

        // Step 3 — process the command
        processCommand(command);
    }
}

// Process command
void DeviceController::processCommand(string command) {
    if (command == "EXIT") {
        isRunning = false;
        cout << "Exiting program..." << endl;
        return;
    }

    // Check if LED command
    if (command.substr(0, 3) == "LED") {
        // extract part after "LED:"
        string ledCmd = command.substr(4);   // e.g. "ON", "OFF", "101"

        // POLYMORPHISM in action
        // control() calls LED's version
        led.control(ledCmd);

        // send through UART to board
        uart.send(command + "\n");
    }

    // Check if SEG command
    else if (command.substr(0, 3) == "SEG") {
        // extract part after "SEG:"
        string segCmd = command.substr(4);   // e.g. "5", "CLEAR"

        // POLYMORPHISM in action
        // control() calls SevenSegment's version
        seg.control(segCmd);

        // send through UART to board
        uart.send(command + "\n");
    }

    else {
        cout << "[ERROR] Unknown command: " << command << endl;
        showMenu();
    }
}

// Destructor
DeviceController::~DeviceController() {
    uart.closePort();
    cout << "DeviceController destroyed" << endl;
}