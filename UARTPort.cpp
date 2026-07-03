#include "../include/UARTPort.h"
#include <iostream>

using namespace std;

// Constructor
UARTPort::UARTPort(string portName, int baudRate) {
    this->portName = portName;
    this->baudRate = baudRate;
    this->hSerial  = INVALID_HANDLE_VALUE;
    this->isOpen   = false;
    cout << "[UART] Port created: " << portName << endl;
    cout << "[UART] Baud rate: "   << baudRate  << endl;
}

// Open serial port
bool UARTPort::openPort() {
    // Step 1 — open the port
    hSerial = CreateFileA(
        portName.c_str(),              // port name e.g. "COM3"
        GENERIC_READ | GENERIC_WRITE,  // read and write access
        0,                             // no sharing
        NULL,                          // no security
        OPEN_EXISTING,                 // port must already exist
        0,                             // no special flags
        NULL                           // no template
    );

    // Step 2 — check if opened successfully
    if (hSerial == INVALID_HANDLE_VALUE) {
        cout << "[UART] Error: Could not open " << portName << endl;
        return false;
    }

    // Step 3 — configure baud rate and settings
    DCB dcbSerialParams = {0};
    dcbSerialParams.DCBlength = sizeof(dcbSerialParams);
    GetCommState(hSerial, &dcbSerialParams);
    dcbSerialParams.BaudRate = baudRate;   // set baud rate
    dcbSerialParams.ByteSize = 8;          // 8 data bits
    dcbSerialParams.StopBits = ONESTOPBIT; // 1 stop bit
    dcbSerialParams.Parity   = NOPARITY;   // no parity
    SetCommState(hSerial, &dcbSerialParams);

    // Step 4 — set timeouts
    COMMTIMEOUTS timeouts = {0};
    timeouts.ReadIntervalTimeout         = 50;
    timeouts.ReadTotalTimeoutConstant    = 50;
    timeouts.ReadTotalTimeoutMultiplier  = 10;
    timeouts.WriteTotalTimeoutConstant   = 50;
    timeouts.WriteTotalTimeoutMultiplier = 10;
    SetCommTimeouts(hSerial, &timeouts);

    isOpen = true;
    cout << "[UART] Port opened successfully: " << portName << endl;
    return true;
}

// Send message through UART
bool UARTPort::send(string message) {
    if (!isOpen) {
        cout << "[UART] Error: Port not open" << endl;
        return false;
    }

    DWORD bytesWritten;

    // WriteFile sends data through serial port wire
    bool result = WriteFile(
        hSerial,                // which port
        message.c_str(),        // what to send
        message.length(),       // how many bytes
        &bytesWritten,          // how many actually sent
        NULL                    // no overlapping
    );

    if (result) {
        cout << "[UART] Sent: " << message << endl;
        cout << "[UART] Bytes sent: " << bytesWritten << endl;
    }
    else {
        cout << "[UART] Error: Failed to send" << endl;
    }

    return result;
}

// Receive message from UART
string UARTPort::receive() {
    if (!isOpen) {
        cout << "[UART] Error: Port not open" << endl;
        return "";
    }

    char buffer[256] = {0};
    DWORD bytesRead;

    // ReadFile receives data from serial port wire
    ReadFile(
        hSerial,     // which port
        buffer,      // where to store data
        255,         // max bytes to read
        &bytesRead,  // how many actually read
        NULL         // no overlapping
    );

    string received(buffer);
    if (bytesRead > 0) {
        cout << "[UART] Received: " << received << endl;
    }

    return received;
}

// Close serial port
void UARTPort::closePort() {
    if (isOpen) {
        CloseHandle(hSerial);
        isOpen = false;
        cout << "[UART] Port closed: " << portName << endl;
    }
}

// Getters
bool UARTPort::getIsOpen() {
    return isOpen;
}

string UARTPort::getPortName() {
    return portName;
}

// Destructor
UARTPort::~UARTPort() {
    closePort();
    cout << "[UART] UARTPort object destroyed" << endl;
}