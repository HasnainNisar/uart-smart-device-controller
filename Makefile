CXX      = g++
CXXFLAGS = -Wall -std=c++17 -I./include

SRCS = src/main.cpp \
       src/Peripheral.cpp \
       src/LED.cpp \
       src/SevenSegment.cpp \
       src/UARTPort.cpp \
       src/DeviceController.cpp

TARGET = controller

all:
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET).exe