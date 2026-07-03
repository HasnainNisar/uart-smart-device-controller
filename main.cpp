#include "../include/DeviceController.h"
#include <iostream>

using namespace std;

int main() {
    cout << "Starting UART Smart Device Controller..." << endl;

    // Create DeviceController object
    // Change "COM3" to your actual COM port
    // Check in Device Manager which COM port your board uses
    DeviceController controller("COM3", 9600);

    // Run the program — everything happens inside here
    controller.run();

    cout << "Program ended." << endl;
    return 0;
}