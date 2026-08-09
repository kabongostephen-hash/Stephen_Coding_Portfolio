# BroBank

## Overview

[Describe your banking application and its most important features in 2–4 sentences. Write for a recruiter who has not seen the course assignment.]

## Key Features

- **FIFO Transaction Queue:** Buffers incoming deposits, withdrawals, and transfers in a circular queue with modulo wrap-around indexing.
- **LIFO Undo Engine:** Tracks successful operations on a stack, enabling exact balance rollbacks for the most recent transaction.
- **Graph Reachability & Pathfinding:** Maps transfer connections to an adjacency matrix to compute shortest transfer hops using Breadth-First Search (BFS) and account connection reachability using Depth-First Search (DFS).

## Technical Highlights

- **Modular C Architecture:** Clean separation of header interface declarations (`.h`) and implementation files (`.c`).
- **Abstract Data Types (ADTs):** Custom implementations of fixed-capacity LIFO Stacks and FIFO Circular Queues.
- **Graph Algorithms:** BFS for unweighted shortest paths and DFS for graph reachability with cycle prevention.
- **Defensive State Invariants:** Full input validation ensuring failed or overdrafted transactions never corrupt account balances or undo stacks.

## Project Structure

- `brobank.h` / `brobank.c`: Implements transaction submission, execution, undo rollbacks, and account graph searches.
- `adt.h` / `adt.c`: Contains underlying Stack and Circular Queue Abstract Data Types.
-
## Compile and Run

```bash
gcc -std=c11 -Wall -Wextra *.c -o brobank
./brobank
```

[Adjust the command if needed and explain any required input files.]

## Example

=== BroBank Subsystem Execution Trace ===
1. brobankSubmit(bank, TX_DEPOSIT to Account 0, $100.00) -> Queued (1)
2. brobankProcessNext(bank) -> Account 0 Balance = $100.00 (Undo Stack size = 1)
3. brobankSubmit(bank, TX_WITHDRAW from Account 0, $150.00) -> Queued (1)
4. brobankProcessNext(bank) -> Overdraft Rejected (0) | Account 0 Balance remains = $100.00
5. brobankUndo(bank) -> Deposit Reversed | Account 0 Balance restored = $0.00
6. brobankBFS(bank, src: 0, dst: 2) -> Shortest transfer path = 2 hops

## Design and Testing

Design Decision: To guarantee transaction safety, brobankProcessNext() dequeues and fully validates account IDs, transaction amounts, and balance sufficiency before modifying balances, logging to the undo stack, or recording graph edges.

Meaningful Test: Tested circular queue boundary conditions at CAPACITY (64 elements) to verify that full queues fail gracefully without memory corruption or index out-of-bounds access.

Bug Fixed: In the graph search grid module (mazeBFS), node coordinate decoding originally divided by total rows (r = curid / maze->rows), causing coordinate misalignment. Updating the formula to divide by width (cols) resolved path-length assertion failures in the test suite.

## Acknowledgments

Developed for ESE 124 (Computer Techniques for Electronic Design) at Stony Brook University, Summer 2026. Starter code, test suites, and assignment requirements were provided by the course instructors. Conceptual guidance on C syntax, pointer validation, and portfolio layout was supported with AI assistance in accordance with course collaboration policies. Also shoutout to the StonyBrook library on the second floor, which housed a great amount of C/C++ I read before taking the course
