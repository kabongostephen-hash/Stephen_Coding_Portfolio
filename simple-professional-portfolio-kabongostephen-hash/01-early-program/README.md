# q4_control_int.c

## Overview

Registers and low-level hardware hardware components require precise bit manipulation (setting, clearing, and toggling specific bits) without altering adjacent bits. This program provides an interactive terminal interface to modify a 32-bit unsigned integer using bitwise operators.

The program operates on a 32-bit integer (`unsigned int value`) initialized via hexadecimal input. Control flow is managed via a menu loop executing bitwise masks:
* **Set Bit (S):** Uses bitwise OR with a left-shifted mask (`value |= (1U << bit)`).
* **Reset Bit (R):** Uses bitwise AND with a negated left-shifted mask (`value &= ~(1U << bit)`).
* **Flip Bit (F):** Uses bitwise XOR with a left-shifted mask (`value ^= (1U << bit)`).
* **Bounds Checking:** Verifies bit position input ($0 \le \text{bit} < 32$) to prevent undefined shift behavior.

## Skills Demonstrated

* Bitwise operators (`|`, `&`, `^`, `~`, `<<`)
* Input buffer sanitation with `scanf`
* Interactive control flow and menu loops
* Boundary validation for bit ranges (0–31)

## Compile and Run
```bash
gcc -std=c11 -Wall -Wextra -Wpedantic q4_control_int.c -o bit_control
./bit_control





## Example

Initial setup. Enter starting hex value: 0x00
Choose an option: S
Enter bit position to set (0-31): 3
Value updated.
Choose an option: D
Current Value (Hex): 0x00000008



## What I Learned
I looked up Switch behavior for this exercise in specific, since it seemed a better arlternative than a string of if statements. 

