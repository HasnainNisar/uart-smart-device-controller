#include "../include/Peripheral.h"
#include <iostream>

using namespace std;

// Constructor — sets name and type
Peripheral::Peripheral(string name, string type) {
    this->name = name;
    this->type = type;
}

// Destructor
Peripheral::~Peripheral() {
    cout << "Peripheral " << name << " destroyed" << endl;
}

// Getter functions
string Peripheral::getName() {
    return name;
}

string Peripheral::getType() {
    return type;
}