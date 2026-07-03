# UART-Based Smart Device Controller

Two-sided embedded system: PC-side C++ OOP application 
communicates over UART with DE1-SoC Linux board to 
remotely control LEDs and 7-segment displays.

## System Architecture
C (Windows)                    DE1-SoC Board (Linux)
C++ OOP App                     Embedded C Program
sends "LED:ON"  →→ UART →→    receives command
sends "SEG:5"   →→ UART →→    writes to hardware
LEDs / 7-seg react

## Hardware Addresses
| Peripheral | Address | Value |
|---|---|---|
| LEDR (10 LEDs) | 0xFF200000 | 0x3FF = all ON |
| HEX0-HEX3 | 0xFF200020 | segment pattern |
| HEX4-HEX5 | 0xFF200030 | segment pattern |

## OOP Concepts
| Concept | Where |
|---|---|
| Encapsulation | UARTPort — private serial details |
| Inheritance | LED, SevenSegment extend Peripheral |
| Polymorphism | control() overridden in each child |
| Composition | DeviceController contains all objects |

## Commands
| Command | Action |
|---|---|
| LED:ON | All 10 LEDs ON |
| LED:OFF | All 10 LEDs OFF |
| SEG:5 | Show digit 5 on display |
| SEG:CLEAR | Clear all displays |
| EXIT | Quit program |

## Tools
- VS Code, MSYS2, g++, PuTTY
- DE1-SoC FPGA Board (Intel Cyclone V)
- Linux /dev/mem, /dev/ttyS0
