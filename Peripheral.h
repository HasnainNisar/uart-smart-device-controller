#ifndef PERIPHERAL_H
#define PERIPHERAL_H

#include <string>


class Peripheral {
protected:
    std::string name;    
    std::string type;    

public:
    // Constructor
    Peripheral(std::string name, std::string type);


    // This is POLYMORPHISM
    virtual void control(std::string command) = 0;

    // Virtual destructor 
    virtual ~Peripheral();

    // Getter functions
    std::string getName();
    std::string getType();
};

#endif