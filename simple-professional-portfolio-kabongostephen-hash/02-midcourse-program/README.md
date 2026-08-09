# exercise7.c

## Overview

This module demonstrates low-level memory handling in C, including pass-by-reference parameter updating, pointer arithmetic for array traversal, in-place array manipulation, and dynamic heap allocation using `malloc` and `free`.
## Skills Demonstrated

* Pointer arithmetic and dereferencing
* Dynamic heap memory allocation (`malloc`, `free`)
* Pass-by-value vs. pass-by-reference semantics
* Defensive programming with `NULL` pointer checks
## Compile and Run

```bash
gcc -std=c11 -Wall -Wextra exercise7.c -o exercise7
./exercise7



## Example

Enter the number of Integers:
3
Enter Value: 1: 10
Enter Value: 2: 20
Enter Value: 3: 30
Reversed Array: 30 20 10 
Average: 20.00

## Design and Testing

The sumWithPointers function was explicitly designed to traverse arrays using pointer incrementation (*ptr++) instead of array indexing (arr[i]) to demonstrate raw address manipulation. Memory allocated in runDynamicArrayDemo is freed immediately after use. All functions were tested against NULL pointers, single-element arrays, and negative array lengths to ensure zero crashes or memory leaks.
