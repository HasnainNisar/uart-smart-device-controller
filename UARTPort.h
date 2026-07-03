#ifndef UARTPORT_H
#define UARTPORT_H

#include <string>
#include <windows.h>    // Windows serial port API

// UARTPort class — handles all serial communication
// This class demonstrates ENCAPSULATION
// all serial port details are hidden inside private section

class UARTPort {

private:
    // These are hidden from outside world — ENCAPSULATION
    std::string portName;    // e.g. "COM3"
    int baudRate;            // e.g. 9600
    HANDLE hSerial;          // Windows serial port handle
    bool isOpen;             // tracks if port is open

public:
    // Constructor — takes port name and baud rate
    UARTPort(std::string portName, int baudRate);

    // Open the serial port
    bool openPort();

    // Send a command through UART
    bool send(std::string message);

    // Receive data from UART
    std::string receive();

    // Close the serial port
    void closePort();

    // Getter
    bool getIsOpen();
    std::string getPortName();

    // Destructor
    ~UARTPort();
};

#endif